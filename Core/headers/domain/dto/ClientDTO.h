#ifndef LETI_ESOFT_26_27_B6_CLIENTDTO_H
#define LETI_ESOFT_26_27_B6_CLIENTDTO_H

#include <string>

using namespace std;

/**
 * Data Transfer Object (DTO) carrying client data across architectural layers.
 * Contains no business logic or validation rules; attributes are public by design.
 */
class ClientDTO {
public:
    wstring name;
    wstring citizenCardNumber;
    wstring nhsNumber;
    wstring birthDate;
    wstring sex;
    wstring taxIdentificationNumber;
    wstring phoneNumber;
    wstring email;

    ClientDTO() = default;

    ClientDTO(const wstring &name,
              const wstring &citizenCardNumber,
              const wstring &nhsNumber,
              const wstring &birthDate,
              const wstring &sex,
              const wstring &taxIdentificationNumber,
              const wstring &phoneNumber,
              const wstring &email)
        : name(name),
          citizenCardNumber(citizenCardNumber),
          nhsNumber(nhsNumber),
          birthDate(birthDate),
          sex(sex),
          taxIdentificationNumber(taxIdentificationNumber),
          phoneNumber(phoneNumber),
          email(email) {
    }
};

#endif // LETI_ESOFT_26_27_B6_CLIENTDTO_H
