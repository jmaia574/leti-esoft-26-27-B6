#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTEST_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTEST_H

#include <list>
#include <memory>
#include <string>
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/testType/TestType.h"
#include "domain/model/Entity.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTestId.h"
#include "domain/model/Report.h"
#include "domain/model/Sample.h"
#include "domain/shared/Result.h"

using namespace std;

class RegisteredTest : public Entity<RegisteredTestId> {
private:
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> laboratory;
    shared_ptr<TestType> testType;
    list<shared_ptr<TestTypeParameter>> selectedParameters;
    wstring dateOfPrescription;
    wstring sampleCollectionDate;
    list<Sample> samples;
    list<ParameterResult> parameterResults;
    shared_ptr<Report> report;

    void validate(const shared_ptr<Client> &client,
                  const shared_ptr<ClinicalAnalysisLaboratory> &laboratory,
                  const shared_ptr<TestType> &testType,
                  const list<shared_ptr<TestTypeParameter>> &selectedParameters,
                  const wstring &dateOfPrescription,
                  const wstring &sampleCollectionDate) const;

    Result validatePendingDiagnosis() const;

public:
    static bool isValidDate(const wstring &value);

    RegisteredTest(const wstring &testId,
                   shared_ptr<Client> client,
                   shared_ptr<ClinicalAnalysisLaboratory> laboratory,
                   shared_ptr<TestType> testType,
                   const list<shared_ptr<TestTypeParameter>> &selectedParameters,
                   const wstring &dateOfPrescription,
                   const wstring &sampleCollectionDate);

    const wstring &getTestId() const;
    shared_ptr<Client> getClient() const;
    shared_ptr<ClinicalAnalysisLaboratory> getLaboratory() const;
    shared_ptr<TestType> getTestType() const;
    list<shared_ptr<TestTypeParameter>> getSelectedParameters() const;
    const wstring &getLaboratoryCode() const;
    const wstring &getTestTypeCode() const;
    const wstring &getDateOfPrescription() const;
    const wstring &getSampleCollectionDate() const;
    const list<Sample> &getSamples() const;
    list<wstring> getSampleBarcodes() const;
    const list<ParameterResult> &getParameterResults() const;
    shared_ptr<Report> getReport() const;

    bool hasTestId(const wstring &testId) const;
    bool belongsToClient(const wstring &citizenCardNumber) const;
    bool belongsToLaboratory(const wstring &laboratoryCode) const;
    bool hasSamples() const;
    bool hasChemicalAnalysisResults() const;
    bool hasReport() const;
    bool isPendingDiagnosis() const;

    // Lifecycle operations shared across Sprint 4 (US40, US50, US60)
    Result recordSamples(const list<wstring> &barcodes, const wstring &employeeId);
    // Internal recovery operation: only after a failed sample registration save.
    void rollbackRecordedSamples() noexcept;
    Result addParameterResult(const ParameterResult &result);
    Result assignReport(shared_ptr<Report> report);
    void clearReport();
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTEST_H
