#include "domain/services/RegisteredTestService.h"
#include "domain/mappers/RegisteredTestMapper.h"
#include "domain/shared/StringUtils.h"
#include <algorithm>
#include <stdexcept>
#include <set>
#include <utility>

RegisteredTestService::RegisteredTestService(
    shared_ptr<ClientRepository> clientRepo,
    shared_ptr<ClinicalAnalysisLaboratoryRepository> labRepo,
    shared_ptr<TestTypeRepository> testTypeRepo,
    shared_ptr<RegisteredTestRepository> testRepo,
    shared_ptr<BarcodeGenerator> barcodeGenerator
) : clientRepo(std::move(clientRepo)),
    labRepo(std::move(labRepo)),
    testTypeRepo(std::move(testTypeRepo)),
    testRepo(std::move(testRepo)),
    barcodeGenerator(std::move(barcodeGenerator)) {
    if (!this->clientRepo || !this->labRepo ||
        !this->testTypeRepo || !this->testRepo || !this->barcodeGenerator) {
        throw invalid_argument("RegisteredTestService requires all repositories and a barcode generator.");
    }
}

shared_ptr<RegisteredTest> RegisteredTestService::create(
    const RegisteredTestDTO &dto
) {
    const auto client = clientRepo->getById(dto.citizenCardNumber);
    if (!client || !*client) {
        throw invalid_argument("Client not found.");
    }

    const auto laboratory = labRepo->getById(dto.laboratoryCode);
    if (!laboratory || !*laboratory) {
        throw invalid_argument("Laboratory not found.");
    }

    const auto testType = testTypeRepo->getById(dto.testTypeInternalCode);
    if (!testType || !*testType) {
        throw invalid_argument("Test type not found.");
    }

    const auto selectedParameters = resolveParameters(
        (*testType)->getTestTypeParameters(), dto.parameterIDs
    );

    if (!validateDates(dto.prescriptionDate, dto.sampleCollectionDate)) {
        throw invalid_argument("Invalid prescription or sample collection date.");
    }

    const wstring testId = generateTestId();

    return RegisteredTestMapper::toModel(
        testId, dto, *client, *laboratory, *testType, selectedParameters
    );
}

list<shared_ptr<TestTypeParameter>> RegisteredTestService::resolveParameters(
    const list<shared_ptr<TestTypeParameter>> &testTypeParameters,
    const list<wstring> &parameterIDs
) {
    if (parameterIDs.empty()) {
        throw invalid_argument("At least one prescribed parameter is required.");
    }

    list<shared_ptr<TestTypeParameter>> selectedParameters;

    for (const auto &parameterID : parameterIDs) {
        const auto found = find_if(
            testTypeParameters.begin(), testTypeParameters.end(),
            [&parameterID](const shared_ptr<TestTypeParameter> &association) {
                return association && association->getParameter() &&
                       association->getParameter()->getID() == parameterID;
            }
        );

        if (found == testTypeParameters.end()) {
            throw invalid_argument("Selected parameter does not belong to the test type.");
        }

        if (find(selectedParameters.begin(), selectedParameters.end(), *found)
            == selectedParameters.end()) {
            selectedParameters.push_back(*found);
        }
    }

    return selectedParameters;
}

bool RegisteredTestService::validateDates(
    const wstring &prescriptionDate,
    const wstring &sampleCollectionDate
) {
    const auto prescription = StringUtils::trim(prescriptionDate);
    const auto collection = StringUtils::trim(sampleCollectionDate);

    return RegisteredTest::isValidDate(prescription) &&
           RegisteredTest::isValidDate(collection) &&
           collection >= prescription;
}

wstring RegisteredTestService::generateTestId() {
    // RT- plus at most 17 digits fits RegisteredTestId's 20-character limit.
    for (unsigned long long number = 1; number <= 99999999999999999ULL; ++number) {
        const wstring candidate = L"RT-" + to_wstring(number);
        if (!testRepo->getById(make_shared<RegisteredTestId>(candidate))) {
            return candidate;
        }
    }
    throw runtime_error("No test identifier available.");
}

Result RegisteredTestService::save(shared_ptr<RegisteredTest> test) {
    if (!test) {
        return Result::NOK(L"Registered test object not provided.");
    }
    return testRepo->save(test);
}


list<shared_ptr<RegisteredTest>> RegisteredTestService::getEligibleTests(
    const wstring &laboratoryCode
) {
    return this->testRepo->findEligibleTests(laboratoryCode);
}

Result RegisteredTestService::recordSamples(const wstring &testId,
                                             int numberOfSamples,
                                             const wstring &employeeId,
                                             const wstring &laboratoryCode) {
    shared_ptr<RegisteredTest> test;

    // No persistent state is changed during validation and barcode generation.
    try {
        const auto found = this->testRepo->getById(testId);
        if (!found || !*found) {
            return Result::NOK(L"Registered test not found.");
        }
        test = *found;

        if (!test->belongsToLaboratory(laboratoryCode)) {
            return Result::NOK(L"The test does not belong to the current laboratory.");
        }
        if (test->hasSamples()) {
            return Result::NOK(L"Samples have already been recorded for this test.");
        }
        if (numberOfSamples <= 0) {
            return Result::NOK(L"The number of samples must be positive.");
        }
        if (StringUtils::trim(employeeId).empty()) {
            return Result::NOK(L"The authenticated employee ID is required.");
        }

        // Check across the whole repository, not just the current laboratory.
        set<wstring> usedBarcodes;
        for (const auto &registeredTest : this->testRepo->getAll()) {
            for (const auto &sample : registeredTest->getSamples()) {
                usedBarcodes.insert(sample.getBarcode());
            }
        }

        list<wstring> barcodes;
        for (int i = 0; i < numberOfSamples; ++i) {
            const wstring barcode = this->barcodeGenerator->generateBarcode();
            if (!usedBarcodes.insert(barcode).second) {
                return Result::NOK(L"Duplicate sample barcode generated.");
            }
            barcodes.push_back(barcode);
        }

        // RegisteredTest creates the entire collection before committing it.
        const Result recorded = test->recordSamples(barcodes, employeeId);
        if (recorded.isNOK()) {
            return recorded;
        }
    } catch (...) {
        return Result::NOK(L"Sample validation, barcode generation or creation failed.");
    }

    // Only roll back after a successful association of the new samples.
    // The memory repository shares this very same RegisteredTest instance.
    try {
        Result saved = this->testRepo->save(test);
        if (saved.isNOK()) {
            test->rollbackRecordedSamples();
        }
        return saved;
    } catch (...) {
        test->rollbackRecordedSamples();
        return Result::NOK(L"Sample persistence failed.");
    }
}
list<shared_ptr<RegisteredTest>> RegisteredTestService::filterCompleted(
    const list<shared_ptr<RegisteredTest>> &tests
) const {
    list<shared_ptr<RegisteredTest>> completed;
    for (const shared_ptr<RegisteredTest> &test : tests) {
        if (test && test->hasReport()) {
            completed.push_back(test);
        }
    }
    return completed;
}

list<shared_ptr<RegisteredTest>> RegisteredTestService::sortByCollectionDateDesc(
    list<shared_ptr<RegisteredTest>> tests
) const {
    tests.sort([](const shared_ptr<RegisteredTest> &a,
                  const shared_ptr<RegisteredTest> &b) {
        return a->getSampleCollectionDate() > b->getSampleCollectionDate();
    });
    return tests;
}

list<shared_ptr<RegisteredTest>> RegisteredTestService::getCompletedTestsByClient(
    const wstring &citizenCardNumber
) {
    const wstring trimmedCC = StringUtils::trim(citizenCardNumber);
    if (trimmedCC.empty()) {
        return {};
    }

    const list<shared_ptr<RegisteredTest>> tests =
        testRepo->getByClientCitizenCardNumber(trimmedCC);
    const list<shared_ptr<RegisteredTest>> completed = filterCompleted(tests);
    return sortByCollectionDateDesc(completed);
}

shared_ptr<RegisteredTest> RegisteredTestService::getCompletedTestById(
    const wstring &citizenCardNumber,
    const wstring &testId
) {
    const wstring trimmedCC = StringUtils::trim(citizenCardNumber);
    const wstring trimmedId = StringUtils::trim(testId);
    if (trimmedCC.empty() || trimmedId.empty()) {
        return nullptr;
    }

    const optional<shared_ptr<RegisteredTest>> testOpt = testRepo->getById(trimmedId);
    if (!testOpt.has_value() || !testOpt.value()) {
        return nullptr;
    }

    const shared_ptr<RegisteredTest> test = testOpt.value();
    if (!test->belongsToClient(trimmedCC) || !test->hasReport()) {
        return nullptr;
    }

    return test;
}
