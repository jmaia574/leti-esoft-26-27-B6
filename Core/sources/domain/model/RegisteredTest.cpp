#include "domain/model/RegisteredTest.h"

#include <stdexcept>
#include <utility>
#include "domain/shared/StringUtils.h"

namespace {

bool isValidIsoDate(const wstring &value) {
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
    const int month = stoi(trimmed.substr(5, 2));
    const int day = stoi(trimmed.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

} // namespace

RegisteredTest::RegisteredTest(const wstring &testId,
                               shared_ptr<Client> client,
                               const wstring &laboratoryCode,
                               const wstring &testTypeCode,
                               const wstring &dateOfPrescription,
                               const wstring &sampleCollectionDate)
    : Entity<RegisteredTestId>(make_shared<RegisteredTestId>(testId)) {
    const wstring trimmedLab = StringUtils::trim(laboratoryCode);
    const wstring trimmedType = StringUtils::trim(testTypeCode);
    const wstring trimmedPrescription = StringUtils::trim(dateOfPrescription);
    const wstring trimmedCollection = StringUtils::trim(sampleCollectionDate);

    validate(client, trimmedLab, trimmedType, trimmedPrescription, trimmedCollection);

    this->client = std::move(client);
    this->laboratoryCode = trimmedLab;
    this->testTypeCode = trimmedType;
    this->dateOfPrescription = trimmedPrescription;
    this->sampleCollectionDate = trimmedCollection;
}

void RegisteredTest::validate(const shared_ptr<Client> &client,
                              const wstring &laboratoryCode,
                              const wstring &testTypeCode,
                              const wstring &dateOfPrescription,
                              const wstring &sampleCollectionDate) const {
    if (!client) {
        throw invalid_argument("RegisteredTest requires a valid Client.");
    }
    if (laboratoryCode.empty()) {
        throw invalid_argument("RegisteredTest requires a laboratory code.");
    }
    if (testTypeCode.empty()) {
        throw invalid_argument("RegisteredTest requires a test type code.");
    }
    if (!isValidIsoDate(dateOfPrescription) || !isValidIsoDate(sampleCollectionDate)) {
        throw invalid_argument("RegisteredTest dates must follow YYYY-MM-DD format.");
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

const wstring &RegisteredTest::getLaboratoryCode() const {
    return this->laboratoryCode;
}

const wstring &RegisteredTest::getTestTypeCode() const {
    return this->testTypeCode;
}

const wstring &RegisteredTest::getDateOfPrescription() const {
    return this->dateOfPrescription;
}

const wstring &RegisteredTest::getSampleCollectionDate() const {
    return this->sampleCollectionDate;
}

const list<wstring> &RegisteredTest::getSampleBarcodes() const {
    return this->sampleBarcodes;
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

bool RegisteredTest::hasSamples() const {
    return !this->sampleBarcodes.empty();
}

bool RegisteredTest::hasChemicalAnalysisResults() const {
    return !this->parameterResults.empty();
}

bool RegisteredTest::hasReport() const {
    return this->report != nullptr;
}

bool RegisteredTest::isPendingDiagnosis() const {
    return hasChemicalAnalysisResults() && !hasReport();
}

Result RegisteredTest::addSampleBarcode(const wstring &barcode) {
    const wstring trimmed = StringUtils::trim(barcode);
    if (trimmed.empty()) {
        return Result::NOK(L"Sample barcode cannot be empty.");
    }
    this->sampleBarcodes.push_back(trimmed);
    return Result::OK();
}

Result RegisteredTest::addParameterResult(const ParameterResult &result) {
    this->parameterResults.push_back(result);
    return Result::OK();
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