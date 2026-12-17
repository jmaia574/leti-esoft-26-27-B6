#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTEST_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTEST_H

#include <list>
#include <memory>
#include <string>
#include "domain/model/Client.h"
#include "domain/model/Entity.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTestId.h"
#include "domain/model/Report.h"
#include "domain/shared/Result.h"

using namespace std;

class RegisteredTest : public Entity<RegisteredTestId> {
private:
    shared_ptr<Client> client;
    wstring laboratoryCode;
    wstring testTypeCode;
    wstring dateOfPrescription;
    wstring sampleCollectionDate;
    list<wstring> sampleBarcodes;
    list<ParameterResult> parameterResults;
    shared_ptr<Report> report;

    void validate(const shared_ptr<Client> &client,
                  const wstring &laboratoryCode,
                  const wstring &testTypeCode,
                  const wstring &dateOfPrescription,
                  const wstring &sampleCollectionDate) const;

    Result validatePendingDiagnosis() const;

public:
    RegisteredTest(const wstring &testId,
                   shared_ptr<Client> client,
                   const wstring &laboratoryCode,
                   const wstring &testTypeCode,
                   const wstring &dateOfPrescription,
                   const wstring &sampleCollectionDate);

    const wstring &getTestId() const;
    shared_ptr<Client> getClient() const;
    const wstring &getLaboratoryCode() const;
    const wstring &getTestTypeCode() const;
    const wstring &getDateOfPrescription() const;
    const wstring &getSampleCollectionDate() const;
    const list<wstring> &getSampleBarcodes() const;
    const list<ParameterResult> &getParameterResults() const;
    shared_ptr<Report> getReport() const;

    bool hasTestId(const wstring &testId) const;
    bool belongsToClient(const wstring &citizenCardNumber) const;
    bool hasSamples() const;
    bool hasChemicalAnalysisResults() const;
    bool hasReport() const;
    bool isPendingDiagnosis() const;

    // Lifecycle operations shared across Sprint 4 (US40, US50, US60)
    Result addSampleBarcode(const wstring &barcode);
    Result addParameterResult(const ParameterResult &result);
    Result assignReport(shared_ptr<Report> report);
    void clearReport();
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTEST_H