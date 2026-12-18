#include "domain/model/RegisteredTest.h"

#include <ctime>
#include <set>
#include <stdexcept>
#include <utility>
#include "domain/shared/StringUtils.h"

namespace {

bool isAllAsciiDigits(const wstring &value) {
    if (value.empty()) {
        return false;
    }
    for (wchar_t ch : value) {
        if (ch < L'0' || ch > L'9') {
            return false;
        }
    }
    return true;
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

} // namespace

RegisteredTest::RegisteredTest(const wstring &testId,
                               shared_ptr<Client> client,
                               shared_ptr<ClinicalAnalysisLaboratory> laboratory,
                               shared_ptr<TestType> testType,
                               list<shared_ptr<Parameter>> prescribedParameters,
                               const wstring &dateOfPrescription,
                               const wstring &sampleCollectionDate)
    : Entity<RegisteredTestId>(make_shared<RegisteredTestId>(testId)) {
    const wstring trimmedPrescriptionDate = StringUtils::trim(dateOfPrescription);
    const wstring trimmedCollectionDate = StringUtils::trim(sampleCollectionDate);

    validate(client, laboratory, testType, prescribedParameters,
             trimmedPrescriptionDate, trimmedCollectionDate);

    this->client = std::move(client);
    this->laboratory = std::move(laboratory);
    this->testType = std::move(testType);
    this->prescribedParameters = std::move(prescribedParameters);
    this->dateOfPrescription = trimmedPrescriptionDate;
    this->sampleCollectionDate = trimmedCollectionDate;
}

void RegisteredTest::validate(const shared_ptr<Client> &client,
                              const shared_ptr<ClinicalAnalysisLaboratory> &laboratory,
                              const shared_ptr<TestType> &testType,
                              const list<shared_ptr<Parameter>> &prescribedParameters,
                              const wstring &dateOfPrescription,
                              const wstring &sampleCollectionDate) const {
    if (!client) {
        throw invalid_argument("Registered test must be associated with a registered client.");
    }
    if (!laboratory) {
        throw invalid_argument("Registered test must be associated with a clinical analysis laboratory.");
    }
    if (!testType) {
        throw invalid_argument("Registered test must be associated with a test type.");
    }
    if (prescribedParameters.empty()) {
        throw invalid_argument("Registered test must specify at least one prescribed parameter.");
    }

    set<wstring> seenParamIds;
    for (const shared_ptr<Parameter> &param : prescribedParameters) {
        if (!param) {
            throw invalid_argument("Prescribed parameter cannot be null.");
        }
        if (!seenParamIds.insert(param->getID()).second) {
            throw invalid_argument("Duplicate prescribed parameter in registered test.");
        }
    }

    if (!isValidDate(dateOfPrescription)) {
        throw invalid_argument("Invalid date of prescription: must be a valid YYYY-MM-DD date.");
    }
    if (!isValidDate(sampleCollectionDate)) {
        throw invalid_argument("Invalid sample collection date: must be a valid YYYY-MM-DD date.");
    }
    if (sampleCollectionDate < dateOfPrescription) {
        throw invalid_argument(
            "Sample collection date cannot be earlier than the date of prescription."
        );
    }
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

const wstring &RegisteredTest::getDateOfPrescription() const {
    return this->dateOfPrescription;
}

const wstring &RegisteredTest::getSampleCollectionDate() const {
    return this->sampleCollectionDate;
}

list<shared_ptr<Parameter>> RegisteredTest::getPrescribedParameters() const {
    return this->prescribedParameters;
}

optional<shared_ptr<Parameter>>
RegisteredTest::getPrescribedParameter(const wstring &parameterId) const {
    const wstring trimmed = StringUtils::trim(parameterId);
    for (const shared_ptr<Parameter> &param : this->prescribedParameters) {
        if (param && param->getID() == trimmed) {
            return make_optional<shared_ptr<Parameter>>(param);
        }
    }
    return nullopt;
}

bool RegisteredTest::hasPrescribedParameter(const wstring &parameterId) const {
    return getPrescribedParameter(parameterId).has_value();
}

Result RegisteredTest::addSample(shared_ptr<Sample> sample) {
    if (!sample) {
        return Result::NOK(L"Sample cannot be null.");
    }
    if (hasSampleBarcode(sample->getBarcode())) {
        return Result::NOK(L"Sample barcode is already associated with this test.");
    }
    this->samples.push_back(std::move(sample));
    return Result::OK();
}

bool RegisteredTest::hasSampleBarcode(const wstring &barcode) const {
    const wstring trimmed = StringUtils::trim(barcode);
    if (trimmed.empty()) {
        return false;
    }
    for (const shared_ptr<Sample> &sample : this->samples) {
        if (sample && sample->hasBarcode(trimmed)) {
            return true;
        }
    }
    return false;
}

list<shared_ptr<Sample>> RegisteredTest::getSamples() const {
    return this->samples;
}

Result RegisteredTest::validateBeforeRecording(
        const list<shared_ptr<ParameterResult>> &paramResults) const {
    if (this->reportFinalized) {
        return Result::NOK(
            L"Cannot record results: the diagnostic report for this test has already been finalized."
        );
    }
    if (this->samples.empty()) {
        return Result::NOK(
            L"Cannot record results: no collected samples are associated with this test."
        );
    }
    if (paramResults.empty()) {
        return Result::NOK(L"At least one parameter result must be provided.");
    }

    set<wstring> seenBatch;
    for (const shared_ptr<ParameterResult> &res : paramResults) {
        if (!res) {
            return Result::NOK(L"Parameter result cannot be null.");
        }
        const wstring &paramId = res->getParameterId();
        if (!hasPrescribedParameter(paramId)) {
            return Result::NOK(L"Parameter is not prescribed for this test: " + paramId);
        }
        if (!ParameterResult::isRecordedAtOnOrAfterDate(res->getRecordedAt(), this->sampleCollectionDate)) {
            return Result::NOK(
                L"Analysis date and time cannot be earlier than the test's sample collection date ("
                + this->sampleCollectionDate + L")."
            );
        }
        if (!seenBatch.insert(paramId).second) {
            return Result::NOK(L"Duplicate parameter result in submission for parameter: " + paramId);
        }
        if (this->chemicalAnalysis && this->chemicalAnalysis->hasResultForParameter(paramId)) {
            return Result::NOK(L"A result has already been recorded for parameter: " + paramId);
        }
    }

    return Result::OK();
}

Result RegisteredTest::recordParameterResults(const list<shared_ptr<ParameterResult>> &paramResults) {
    Result precheck = validateBeforeRecording(paramResults);
    if (precheck.isNOK()) {
        return precheck;
    }

    const bool createdHere = (this->chemicalAnalysis == nullptr);
    if (createdHere) {
        this->chemicalAnalysis = make_shared<ChemicalAnalysis>();
    }

    Result addResult = this->chemicalAnalysis->addParameterResults(paramResults);
    if (addResult.isNOK() && createdHere) {
        this->chemicalAnalysis.reset();
    }
    return addResult;
}

void RegisteredTest::rollbackRecordedResults(const list<wstring> &parameterIds, bool hadAnalysisBefore) {
    if (!this->chemicalAnalysis) {
        return;
    }
    this->chemicalAnalysis->removeParameterResultsByIds(parameterIds);
    if (!hadAnalysisBefore && this->chemicalAnalysis->countResults() == 0) {
        this->chemicalAnalysis.reset();
    }
}

shared_ptr<ChemicalAnalysis> RegisteredTest::getChemicalAnalysis() const {
    return this->chemicalAnalysis;
}

bool RegisteredTest::hasChemicalAnalysis() const {
    return this->chemicalAnalysis != nullptr && this->chemicalAnalysis->countResults() > 0;
}

bool RegisteredTest::isChemicalAnalysisComplete() const {
    return this->chemicalAnalysis != nullptr &&
           this->chemicalAnalysis->isCompleteFor(this->prescribedParameters);
}

bool RegisteredTest::isReportFinalized() const {
    return this->reportFinalized;
}

Result RegisteredTest::markReportFinalized() {
    if (!isChemicalAnalysisComplete()) {
        return Result::NOK(
            L"Cannot finalize diagnostic report before results are recorded for all prescribed parameters."
        );
    }
    this->reportFinalized = true;
    return Result::OK();
}

bool RegisteredTest::isValidDate(const wstring &dateYmd) {
    const wstring trimmed = StringUtils::trim(dateYmd);
    if (trimmed.length() != 10 || trimmed[4] != L'-' || trimmed[7] != L'-') {
        return false;
    }
    const wstring yearStr = trimmed.substr(0, 4);
    const wstring monthStr = trimmed.substr(5, 2);
    const wstring dayStr = trimmed.substr(8, 2);
    if (!isAllAsciiDigits(yearStr) || !isAllAsciiDigits(monthStr) || !isAllAsciiDigits(dayStr)) {
        return false;
    }
    const int year = stoi(yearStr);
    const int month = stoi(monthStr);
    const int day = stoi(dayStr);
    if (year < 1900 || month < 1 || month > 12) {
        return false;
    }
    const int maxDay = daysInMonth(year, month);
    return day >= 1 && day <= maxDay;
}
