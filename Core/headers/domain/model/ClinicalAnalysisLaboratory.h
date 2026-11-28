#ifndef LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORY_H
#define LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORY_H

#include <string>
#include "domain/model/Entity.h"
#include "domain/model/ClinicalAnalysisLaboratoryId.h"

using namespace std;

class ClinicalAnalysisLaboratory : public Entity<ClinicalAnalysisLaboratoryId> {
private:
    wstring address;
    wstring phoneNumber;
    wstring email;
    wstring openingHour;
    wstring closingHour;

    void validate(const wstring &address,
                  const wstring &phoneNumber,
                  const wstring &email,
                  const wstring &openingHour,
                  const wstring &closingHour) const;

public:
    ClinicalAnalysisLaboratory(const wstring &code,
                               const wstring &address,
                               const wstring &phoneNumber,
                               const wstring &email,
                               const wstring &openingHour,
                               const wstring &closingHour);

    const wstring &getCode() const;
    const wstring &getAddress() const;
    const wstring &getPhoneNumber() const;
    const wstring &getEmail() const;
    const wstring &getOpeningHour() const;
    const wstring &getClosingHour() const;

    bool hasCode(const wstring &code) const;
    bool hasPhoneNumber(const wstring &phoneNumber) const;
    bool hasEmail(const wstring &email) const;

    static bool isValidCode(const wstring &code);
    static bool isValidAddress(const wstring &address);
    static bool isValidPhoneNumber(const wstring &phoneNumber);
    static bool isValidEmail(const wstring &email);
    static bool isValidTimeFormat(const wstring &timeStr);
    static bool areValidOperatingHours(const wstring &openingHour, const wstring &closingHour);
};

#endif // LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORY_H
