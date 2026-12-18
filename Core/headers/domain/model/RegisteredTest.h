#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTEST_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTEST_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/model/ChemicalAnalysis.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/Entity.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTestId.h"
#include "domain/model/Sample.h"
#include "domain/parameter/Parameter.h"
#include "domain/shared/Result.h"
#include "domain/testType/TestType.h"

using namespace std;

class RegisteredTest : public Entity<RegisteredTestId> {
private:
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> laboratory;
    shared_ptr<TestType> testType;
    list<shared_ptr<Parameter>> prescribedParameters;
    wstring dateOfPrescription;
    wstring sampleCollectionDate;
    list<shared_ptr<Sample>> samples;
    shared_ptr<ChemicalAnalysis> chemicalAnalysis;
    bool reportFinalized = false;

    void validate(const shared_ptr<Client> &client,
                  const shared_ptr<ClinicalAnalysisLaboratory> &laboratory,
                  const shared_ptr<TestType> &testType,
                  const list<shared_ptr<Parameter>> &prescribedParameters,
                  const wstring &dateOfPrescription,
                  const wstring &sampleCollectionDate) const;

    Result validateBeforeRecording(const list<shared_ptr<ParameterResult>> &paramResults) const;

public:
    RegisteredTest(const wstring &testId,
                   shared_ptr<Client> client,
                   shared_ptr<ClinicalAnalysisLaboratory> laboratory,
                   shared_ptr<TestType> testType,
                   list<shared_ptr<Parameter>> prescribedParameters,
                   const wstring &dateOfPrescription,
                   const wstring &sampleCollectionDate);

    const wstring &getTestId() const;
    shared_ptr<Client> getClient() const;
    shared_ptr<ClinicalAnalysisLaboratory> getLaboratory() const;
    shared_ptr<TestType> getTestType() const;
    const wstring &getDateOfPrescription() const;
    const wstring &getSampleCollectionDate() const;

    // Prescribed parameters
    list<shared_ptr<Parameter>> getPrescribedParameters() const;
    optional<shared_ptr<Parameter>> getPrescribedParameter(const wstring &parameterId) const;
    bool hasPrescribedParameter(const wstring &parameterId) const;

    // Samples (US40 & US50)
    Result addSample(shared_ptr<Sample> sample);
    bool hasSampleBarcode(const wstring &barcode) const;
    list<shared_ptr<Sample>> getSamples() const;

    // Chemical Analysis (US50)
    Result recordParameterResults(const list<shared_ptr<ParameterResult>> &paramResults);
    void rollbackRecordedResults(const list<wstring> &parameterIds, bool hadAnalysisBefore);
    shared_ptr<ChemicalAnalysis> getChemicalAnalysis() const;
    bool hasChemicalAnalysis() const;
    bool isChemicalAnalysisComplete() const;

    // Diagnosis / Report lifecycle hook (US60 & US31)
    bool isReportFinalized() const;
    Result markReportFinalized();

    static bool isValidDate(const wstring &dateYmd);
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTEST_H
