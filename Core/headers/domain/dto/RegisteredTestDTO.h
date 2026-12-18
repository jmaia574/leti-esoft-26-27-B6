#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTESTDTO_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTESTDTO_H

#include <string>
#include <list>

using namespace std;

class RegisteredTestDTO {
public:
    wstring citizenCardNumber;
    wstring laboratoryCode;
    wstring testTypeInternalCode;
    list<wstring> parameterIDs;
    wstring prescriptionDate;
    wstring sampleCollectionDate;

    RegisteredTestDTO() = default;

    RegisteredTestDTO(const wstring &citizenCardNumber,
                      const wstring &laboratoryCode,
                      const wstring &testTypeInternalCode,
                      const list<wstring> &parameterIDs,
                      const wstring &prescriptionDate,
                      const wstring &sampleCollectionDate)
        : citizenCardNumber(citizenCardNumber),
          laboratoryCode(laboratoryCode),
          testTypeInternalCode(testTypeInternalCode),
          parameterIDs(parameterIDs),
          prescriptionDate(prescriptionDate),
          sampleCollectionDate(sampleCollectionDate) {
    }
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTESTDTO_H