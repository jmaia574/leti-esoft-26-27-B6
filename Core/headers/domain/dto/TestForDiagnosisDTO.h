#ifndef LETI_ESOFT_26_27_B6_TESTFORDIAGNOSISDTO_H
#define LETI_ESOFT_26_27_B6_TESTFORDIAGNOSISDTO_H

#include <string>
#include <vector>

using namespace std;

class TestForDiagnosisDTO {
public:
    wstring testId;
    wstring clientName;
    wstring clientCitizenCardNumber;
    wstring clientTaxIdentificationNumber;
    wstring laboratoryCode;
    wstring testTypeCode;
    wstring dateOfPrescription;
    wstring sampleCollectionDate;
    vector<wstring> parameterResults;

    TestForDiagnosisDTO() = default;

    TestForDiagnosisDTO(const wstring &testId,
                        const wstring &clientName,
                        const wstring &clientCitizenCardNumber,
                        const wstring &clientTaxIdentificationNumber,
                        const wstring &laboratoryCode,
                        const wstring &testTypeCode,
                        const wstring &dateOfPrescription,
                        const wstring &sampleCollectionDate,
                        const vector<wstring> &parameterResults)
        : testId(testId),
          clientName(clientName),
          clientCitizenCardNumber(clientCitizenCardNumber),
          clientTaxIdentificationNumber(clientTaxIdentificationNumber),
          laboratoryCode(laboratoryCode),
          testTypeCode(testTypeCode),
          dateOfPrescription(dateOfPrescription),
          sampleCollectionDate(sampleCollectionDate),
          parameterResults(parameterResults) {
    }
};

#endif // LETI_ESOFT_26_27_B6_TESTFORDIAGNOSISDTO_H