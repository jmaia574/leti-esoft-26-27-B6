#ifndef LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYDTO_H
#define LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYDTO_H

#include <string>

using namespace std;

/**
 * Data Transfer Object (DTO) carrying clinical analysis laboratory data across architectural layers.
 * Contains no business logic or validation rules; attributes are public by design.
 */
class ClinicalAnalysisLaboratoryDTO {
public:
    wstring code;
    wstring address;
    wstring phoneNumber;
    wstring email;
    wstring openingHour;
    wstring closingHour;

    ClinicalAnalysisLaboratoryDTO() = default;

    ClinicalAnalysisLaboratoryDTO(const wstring &code,
                                  const wstring &address,
                                  const wstring &phoneNumber,
                                  const wstring &email,
                                  const wstring &openingHour,
                                  const wstring &closingHour)
        : code(code),
          address(address),
          phoneNumber(phoneNumber),
          email(email),
          openingHour(openingHour),
          closingHour(closingHour) {
    }
};

#endif // LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYDTO_H
