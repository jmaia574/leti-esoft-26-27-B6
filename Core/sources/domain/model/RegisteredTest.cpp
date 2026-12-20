#include "domain/model/RegisteredTest.h"

#include <algorithm>
#include <stdexcept>
#include <set>
#include <utility>
#include "domain/shared/StringUtils.h"

bool RegisteredTest::isValidDate(const wstring &value) {
    const wstring trimmed = StringUtils::trim(value);
    if (trimmed.length() != 10 || trimmed[4] != L'-' || trimmed[7] != L'-') {
        return false;
    }
    for (size_t i = 0; i < trimmed.length(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (trimmed[i] < L'0' || trimmed[i] > L'9') {
            return false;
        }
    }
    const int year = stoi(trimmed.substr(0, 4));
    const int month = stoi(trimmed.substr(5, 2));
    const int day = stoi(trimmed.substr(8, 2));
    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    const int daysInMonth[] = {31, 28, 31, 30, 31, 30,
                               31, 31, 30, 31, 30, 31};
    const bool leapYear = year % 400 == 0 ||
                          (year % 4 == 0 && year % 100 != 0);
    const int maxDay = daysInMonth[month - 1] +
                       (month == 2 && leapYear ? 1 : 0);
    return day <= maxDay;
}


RegisteredTest::RegisteredTest(const wstring &testId,
                               shared_ptr<Client> client,
                               shared_ptr<ClinicalAnalysisLaboratory> laboratory,
                               shared_ptr<TestType> testType,
                               const list<shared_ptr<TestTypeParameter>> &selectedParameters,
                               const wstring &dateOfPrescription,
                               const wstring &sampleCollectionDate)
    : Entity<RegisteredTestId>(make_shared<RegisteredTestId>(testId)) {
    const wstring trimmedPrescription = StringUtils::trim(dateOfPrescription);
    const wstring trimmedCollection = StringUtils::trim(sampleCollectionDate);

    validate(client, laboratory, testType, selectedParameters,
             trimmedPrescription, trimmedCollection);

    this->client = std::move(client);
    this->laboratory = std::move(laboratory);
    this->testType = std::move(testType);
    this->selectedParameters = selectedParameters;
    this->dateOfPrescription = trimmedPrescription;
    this->sampleCollectionDate = trimmedCollection;
}

void RegisteredTest::validate(const shared_ptr<Client> &client,
                              const shared_ptr<ClinicalAnalysisLaboratory> &laboratory,
                              const shared_ptr<TestType> &testType,
                              const list<shared_ptr<TestTypeParameter>> &selectedParameters,
                              const wstring &dateOfPrescription,
                              const wstring &sampleCollectionDate) const {
    if (!client) {
        throw invalid_argument("RegisteredTest requires a valid Client.");
    }
    if (!laboratory) {
        throw invalid_argument("RegisteredTest requires a valid laboratory.");
    }
    if (!testType) {
        throw invalid_argument("RegisteredTest requires a valid test type.");
    }
    if (selectedParameters.empty()) {
        throw invalid_argument("At least one prescribed parameter is required.");
    }
    const auto availableParameters = testType->getTestTypeParameters();
    for (const auto &selected : selectedParameters) {
        if (!selected || std::find(availableParameters.begin(),
                                   availableParameters.end(), selected)
                         == availableParameters.end()) {
            throw invalid_argument("Selected parameter does not belong to the test type.");
        }
    }
    if (!isValidDate(dateOfPrescription) || !isValidDate(sampleCollectionDate)) {
        throw invalid_argument("RegisteredTest dates must be valid YYYY-MM-DD dates.");
    }
    if (sampleCollectionDate < dateOfPrescription) {
        throw invalid_argument(
            "Sample collection date cannot be earlier than the prescription date."
        );
    }
}

Result RegisteredTest::validatePendingDiagnosis() const {
    if (!hasChemicalAnalysisResults()) {
        return Result::NOK(
            L"Cannot diagnose test: chemical analysis results have not been recorded yet."
        );
    }

    if (hasReport()) {
        return Result::NOK(
            L"Cannot diagnose test: a diagnostic report has already been prepared for this test."
        );
    }

    return Result::OK();
}

const wstring &RegisteredTest::getTestId() const {
    return this->id->getValue();
}

shared_ptr<Client> RegisteredTest::getClient() const {
    return this->client;
}

shared_ptr<ClinicalAnalysisLaboratory> RegisteredTest::getLaboratory() const {
    return this->laboratory;
}

shared_ptr<TestType> RegisteredTest::getTestType() const {
    return this->testType;
}

list<shared_ptr<TestTypeParameter>> RegisteredTest::getSelectedParameters() const {
    return this->selectedParameters;
}

const wstring &RegisteredTest::getLaboratoryCode() const {
    return this->laboratory->getCode();
}

const wstring &RegisteredTest::getTestTypeCode() const {
    return this->testType->getInternalCode();
}

const wstring &RegisteredTest::getDateOfPrescription() const {
    return this->dateOfPrescription;
}

const wstring &RegisteredTest::getSampleCollectionDate() const {
    return this->sampleCollectionDate;
}

const list<Sample> &RegisteredTest::getSamples() const {
    return this->samples;
}

list<wstring> RegisteredTest::getSampleBarcodes() const {
    list<wstring> barcodes;
    for (const auto &sample : this->samples) {
        barcodes.push_back(sample.getBarcode());
    }
    return barcodes;
}

const list<ParameterResult> &RegisteredTest::getParameterResults() const {
    return this->parameterResults;
}

shared_ptr<Report> RegisteredTest::getReport() const {
    return this->report;
}

bool RegisteredTest::hasTestId(const wstring &testId) const {
    return RegisteredTestId::toUpperAscii(this->getTestId()) ==
           RegisteredTestId::toUpperAscii(StringUtils::trim(testId));
}

bool RegisteredTest::belongsToClient(const wstring &citizenCardNumber) const {
    return this->client && this->client->hasCitizenCardNumber(citizenCardNumber);
}

bool RegisteredTest::belongsToLaboratory(const wstring &laboratoryCode) const {
    return this->laboratory->hasCode(laboratoryCode);
}

bool RegisteredTest::hasSamples() const {
    return !this->samples.empty();
}

bool RegisteredTest::hasSampleBarcode(const wstring &barcode) const {
    const wstring trimmed = StringUtils::trim(barcode);
    if (trimmed.empty()) {
        return false;
    }
    for (const Sample &sample : this->samples) {
        if (sample.hasBarcode(trimmed)) {
            return true;
        }
    }
    return false;
}

bool RegisteredTest::isChemicalAnalysisComplete() const {
    if (this->selectedParameters.empty()) {
        return false;
    }
    for (const shared_ptr<TestTypeParameter> &association : this->selectedParameters) {
        if (!association || !association->getParameter() ||
            !hasResultForParameter(association->getParameter()->getID())) {
            return false;
        }
    }
    return true;
}

bool RegisteredTest::hasChemicalAnalysisResults() const {
    return isChemicalAnalysisComplete();
}

list<shared_ptr<Parameter>> RegisteredTest::getPrescribedParameters() const {
    list<shared_ptr<Parameter>> params;
    for (const shared_ptr<TestTypeParameter> &association : this->selectedParameters) {
        if (association && association->getParameter()) {
            params.push_back(association->getParameter());
        }
    }
    return params;
}

optional<shared_ptr<Parameter>>
RegisteredTest::getPrescribedParameter(const wstring &parameterId) const {
    const wstring trimmed = StringUtils::trim(parameterId);
    for (const shared_ptr<TestTypeParameter> &association : this->selectedParameters) {
        if (association && association->getParameter() &&
            association->getParameter()->getID() == trimmed) {
            return make_optional<shared_ptr<Parameter>>(association->getParameter());
        }
    }
    return nullopt;
}

bool RegisteredTest::hasPrescribedParameter(const wstring &parameterId) const {
    return getPrescribedParameter(parameterId).has_value();
}

bool RegisteredTest::hasResultForParameter(const wstring &parameterId) const {
    const wstring trimmed = StringUtils::trim(parameterId);
    for (const ParameterResult &entry : this->parameterResults) {
        if (entry.hasParameterCode(trimmed)) {
            return true;
        }
    }
    return false;
}

optional<ParameterResult>
RegisteredTest::getResultForParameter(const wstring &parameterId) const {
    const wstring trimmed = StringUtils::trim(parameterId);
    for (const ParameterResult &entry : this->parameterResults) {
        if (entry.hasParameterCode(trimmed)) {
            return make_optional<ParameterResult>(entry);
        }
    }
    return nullopt;
}

bool RegisteredTest::hasReport() const {
    return this->report != nullptr;
}

bool RegisteredTest::isPendingDiagnosis() const {
    return hasChemicalAnalysisResults() && !hasReport();
}

Result RegisteredTest::recordSamples(const list<wstring> &barcodes,
                                     const wstring &employeeId) {
    if (hasSamples()) {
        return Result::NOK(L"Samples have already been recorded for this test.");
    }
    if (barcodes.empty()) {
        return Result::NOK(L"At least one sample is required.");
    }

    list<Sample> newSamples;
    set<wstring> uniqueBarcodes;

    try {
        for (const auto &barcode : barcodes) {
            if (!uniqueBarcodes.insert(barcode).second) {
                return Result::NOK(L"Duplicate sample barcode.");
            }
            newSamples.emplace_back(barcode, employeeId);
        }
    } catch (const invalid_argument &) {
        return Result::NOK(L"Invalid sample barcode or employee ID.");
    }

    // Commit the entire collection only after all samples are valid.
    Result success = Result::OK();
    this->samples.swap(newSamples);
    return success;
}

void RegisteredTest::rollbackRecordedSamples() noexcept {
    // The test had no samples before recordSamples() succeeded.
    this->samples.clear();
}

Result RegisteredTest::addParameterResult(const ParameterResult &result) {
    this->parameterResults.push_back(result);
    return Result::OK();
}

Result RegisteredTest::validateBeforeRecording(
        const list<ParameterResult> &newResults) const {
    if (hasReport()) {
        return Result::NOK(
            L"Cannot record results: a diagnostic report has already been finalized for this test."
        );
    }
    if (!hasSamples()) {
        return Result::NOK(
            L"Cannot record results: no collected samples are associated with this test."
        );
    }
    if (newResults.empty()) {
        return Result::NOK(L"At least one parameter result must be provided.");
    }

    set<wstring> seenInBatch;
    for (const ParameterResult &res : newResults) {
        const wstring &paramCode = res.getParameterCode();
        if (!hasPrescribedParameter(paramCode)) {
            return Result::NOK(L"Parameter is not prescribed for this test: " + paramCode);
        }
        if (!ParameterResult::isRecordedAtOnOrAfterDate(res.getRecordedAt(), this->sampleCollectionDate)) {
            return Result::NOK(
                L"Analysis date and time cannot be earlier than the test's sample collection date ("
                + this->sampleCollectionDate + L")."
            );
        }
        if (!seenInBatch.insert(paramCode).second) {
            return Result::NOK(L"Duplicate parameter result in submission for parameter: " + paramCode);
        }
        if (hasResultForParameter(paramCode)) {
            return Result::NOK(L"A result has already been recorded for parameter: " + paramCode);
        }
    }

    return Result::OK();
}

Result RegisteredTest::recordParameterResults(const list<ParameterResult> &newResults) {
    Result precheck = validateBeforeRecording(newResults);
    if (precheck.isNOK()) {
        return precheck;
    }

    for (const ParameterResult &res : newResults) {
        this->parameterResults.push_back(res);
    }
    return Result::OK();
}

void RegisteredTest::rollbackRecordedResults(const list<wstring> &parameterCodes) noexcept {
    set<wstring> toRemove;
    for (const wstring &code : parameterCodes) {
        toRemove.insert(StringUtils::trim(code));
    }
    this->parameterResults.remove_if([&toRemove](const ParameterResult &entry) {
        return toRemove.find(entry.getParameterCode()) != toRemove.end();
    });
}

Result RegisteredTest::assignReport(shared_ptr<Report> newReport) {
    if (!newReport) {
        return Result::NOK(L"Report cannot be null.");
    }

    const Result eligibility = validatePendingDiagnosis();
    if (eligibility.isNOK()) {
        return eligibility;
    }

    this->report = std::move(newReport);
    return Result::OK();
}

void RegisteredTest::clearReport() {
    this->report.reset();
}
