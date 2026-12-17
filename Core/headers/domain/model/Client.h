#ifndef LETI_ESOFT_26_27_B6_CLIENT_H
#define LETI_ESOFT_26_27_B6_CLIENT_H

#include <string>
#include "domain/model/Entity.h"
#include "domain/model/ClientId.h"
#include "domain/shared/Result.h"

using namespace std;

class Client : public Entity<ClientId> {
private:
    wstring name;
    wstring nhsNumber;
    wstring birthDate;
    wstring sex;
    wstring taxIdentificationNumber;
    wstring phoneNumber;
    wstring email;

    static wstring normalizeSex(const wstring &sex);

    void validate(const wstring &name,
                  const wstring &nhsNumber,
                  const wstring &birthDate,
                  const wstring &sex,
                  const wstring &taxIdentificationNumber,
                  const wstring &phoneNumber,
                  const wstring &email) const;

    Result validatePersonalData(const wstring &name,
                                const wstring &birthDate,
                                const wstring &sex,
                                const wstring &phoneNumber,
                                const wstring &email) const;

public:
    Client(const wstring &name,
           const wstring &citizenCardNumber,
           const wstring &nhsNumber,
           const wstring &birthDate,
           const wstring &sex,
           const wstring &taxIdentificationNumber,
           const wstring &phoneNumber,
           const wstring &email);

    const wstring &getName() const;
    const wstring &getCitizenCardNumber() const;
    const wstring &getNhsNumber() const;
    const wstring &getBirthDate() const;
    const wstring &getSex() const;
    const wstring &getTaxIdentificationNumber() const;
    const wstring &getPhoneNumber() const;
    const wstring &getEmail() const;

    bool hasCitizenCardNumber(const wstring &citizenCardNumber) const;
    bool hasNhsNumber(const wstring &nhsNumber) const;
    bool hasTaxIdentificationNumber(const wstring &taxIdentificationNumber) const;

    // =====================================================
    // US30 - Update Client Personal Data
    // =====================================================
    // Only personal data can be updated.
    // Official identifiers remain read-only.
    //
    // All fields are validated before any changes are made.
    // =====================================================

    Result updatePersonalData(const wstring &newName,
                              const wstring &newBirthDate,
                              const wstring &newSex,
                              const wstring &newPhoneNumber,
                              const wstring &newEmail);

    // =====================================================
    // Client Validation
    // =====================================================

    static bool isValidName(const wstring &name);
    static bool isValidCitizenCardNumber(const wstring &citizenCardNumber);
    static bool isValidNhsNumber(const wstring &nhsNumber);
    static bool isValidBirthDate(const wstring &birthDate);
    static bool isValidSex(const wstring &sex);
    static bool isValidTaxIdentificationNumber(const wstring &taxIdentificationNumber);
    static bool isValidPhoneNumber(const wstring &phoneNumber);
    static bool isValidEmail(const wstring &email);
};

#endif // LETI_ESOFT_26_27_B6_CLIENT_H