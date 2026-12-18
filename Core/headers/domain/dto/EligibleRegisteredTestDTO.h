#ifndef LETI_ESOFT_26_27_B6_ELIGIBLEREGISTEREDTESTDTO_H
#define LETI_ESOFT_26_27_B6_ELIGIBLEREGISTEREDTESTDTO_H

#include <string>

using namespace std;

/**
 * Data Transfer Object (DTO) carrying the information needed to select
 * an eligible registered test. Contains no business logic or validation rules.
 */
class EligibleRegisteredTestDTO {
public:
    wstring testId;
    wstring clientName;
    wstring citizenCardNumber;
    wstring testTypeDescription;

    EligibleRegisteredTestDTO() = default;

    EligibleRegisteredTestDTO(const wstring &testId,
                              const wstring &clientName,
                              const wstring &citizenCardNumber,
                              const wstring &testTypeDescription)
        : testId(testId),
          clientName(clientName),
          citizenCardNumber(citizenCardNumber),
          testTypeDescription(testTypeDescription) {
    }
};

#endif // LETI_ESOFT_26_27_B6_ELIGIBLEREGISTEREDTESTDTO_H
