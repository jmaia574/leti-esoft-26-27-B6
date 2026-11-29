#include "domain/model/ClinicalAnalysisLaboratory.h"

#include <algorithm>
#include <cwctype>
#include <stdexcept>
#include "domain/shared/StringUtils.h"

ClinicalAnalysisLaboratory::ClinicalAnalysisLaboratory(const wstring &code,
                                                       const wstring &address,
                                                       const wstring &phoneNumber,
                                                       const wstring &email,
                                                       const wstring &openingHour,
                                                       const wstring &closingHour)
    : Entity<ClinicalAnalysisLaboratoryId>(make_shared<ClinicalAnalysisLaboratoryId>(code)) {
    const wstring trimmedAddress = StringUtils::trim(address);
    const wstring trimmedPhone = StringUtils::trim(phoneNumber);
    const wstring trimmedEmail = StringUtils::trim(email);
    const wstring trimmedOpen = StringUtils::trim(openingHour);
    const wstring trimmedClose = StringUtils::trim(closingHour);

    validate(trimmedAddress, trimmedPhone, trimmedEmail, trimmedOpen, trimmedClose);

    this->address = trimmedAddress;
    this->phoneNumber = trimmedPhone;
    this->email = trimmedEmail;
    this->openingHour = trimmedOpen;
    this->closingHour = trimmedClose;
}

void ClinicalAnalysisLaboratory::validate(const wstring &address,
                                          const wstring &phoneNumber,
                                          const wstring &email,
                                          const wstring &openingHour,
                                          const wstring &closingHour) const {
    if (!isValidAddress(address)) {
        throw invalid_argument("Invalid address: address cannot be empty.");
    }
    if (!isValidPhoneNumber(phoneNumber)) {
        throw invalid_argument("Invalid phone number: must contain between 1 and 15 digits.");
    }
    if (!isValidEmail(email)) {
        throw invalid_argument("Invalid e-mail address format.");
    }
    if (!isValidTimeFormat(openingHour)) {
        throw invalid_argument("Invalid opening hour: must follow the 24-hour HH:MM format.");
    }
    if (!isValidTimeFormat(closingHour)) {
        throw invalid_argument("Invalid closing hour: must follow the 24-hour HH:MM format.");
    }
    if (!areValidOperatingHours(openingHour, closingHour)) {
        throw invalid_argument("Invalid operating hours: closing hour must be strictly later than opening hour.");
    }
}

const wstring &ClinicalAnalysisLaboratory::getCode() const {
    return this->id->getValue();
}

const wstring &ClinicalAnalysisLaboratory::getAddress() const {
    return this->address;
}

const wstring &ClinicalAnalysisLaboratory::getPhoneNumber() const {
    return this->phoneNumber;
}

const wstring &ClinicalAnalysisLaboratory::getEmail() const {
    return this->email;
}

const wstring &ClinicalAnalysisLaboratory::getOpeningHour() const {
    return this->openingHour;
}

const wstring &ClinicalAnalysisLaboratory::getClosingHour() const {
    return this->closingHour;
}

bool ClinicalAnalysisLaboratory::hasCode(const wstring &code) const {
    return ClinicalAnalysisLaboratoryId::toUpperAscii(this->getCode()) ==
           ClinicalAnalysisLaboratoryId::toUpperAscii(StringUtils::trim(code));
}

bool ClinicalAnalysisLaboratory::hasPhoneNumber(const wstring &phoneNumber) const {
    return this->phoneNumber == StringUtils::trim(phoneNumber);
}

bool ClinicalAnalysisLaboratory::hasEmail(const wstring &email) const {
    return ClinicalAnalysisLaboratoryId::toUpperAscii(this->email) ==
           ClinicalAnalysisLaboratoryId::toUpperAscii(StringUtils::trim(email));
}

bool ClinicalAnalysisLaboratory::isValidCode(const wstring &code) {
    return ClinicalAnalysisLaboratoryId::isValidCode(code);
}

bool ClinicalAnalysisLaboratory::isValidAddress(const wstring &address) {
    const wstring trimmed = StringUtils::trim(address);
    return !trimmed.empty() && any_of(trimmed.begin(), trimmed.end(), [](wchar_t ch) {
        return !iswspace(ch);
    });
}

bool ClinicalAnalysisLaboratory::isValidPhoneNumber(const wstring &phoneNumber) {
    const wstring trimmed = StringUtils::trim(phoneNumber);
    if (trimmed.empty() || trimmed.size() > 15) {
        return false;
    }
    return all_of(trimmed.begin(), trimmed.end(), [](wchar_t ch) {
        return ch >= L'0' && ch <= L'9';
    });
}

bool ClinicalAnalysisLaboratory::isValidEmail(const wstring &email) {
    const wstring trimmed = StringUtils::trim(email);
    if (trimmed.empty() || trimmed.size() > 254) {
        return false;
    }

    if (any_of(trimmed.begin(), trimmed.end(), [](wchar_t ch) { return iswspace(ch); })) {
        return false;
    }

    const size_t atPos = trimmed.find(L'@');
    if (atPos == wstring::npos || atPos == 0 || atPos == trimmed.size() - 1 ||
        trimmed.find(L'@', atPos + 1) != wstring::npos) {
        return false;
    }

    const wstring local = trimmed.substr(0, atPos);
    const wstring domain = trimmed.substr(atPos + 1);
    if (local.front() == L'.' || local.back() == L'.' || local.find(L"..") != wstring::npos) {
        return false;
    }
    if (domain.front() == L'.' || domain.back() == L'.' || domain.find(L"..") != wstring::npos) {
        return false;
    }

    const size_t lastDot = domain.rfind(L'.');
    if (lastDot == wstring::npos || lastDot == 0 || lastDot == domain.size() - 1) {
        return false;
    }

    const wstring tld = domain.substr(lastDot + 1);
    if (tld.size() < 2) {
        return false;
    }

    return all_of(tld.begin(), tld.end(), [](wchar_t ch) {
        return (ch >= L'A' && ch <= L'Z') || (ch >= L'a' && ch <= L'z');
    });
}

bool ClinicalAnalysisLaboratory::isValidTimeFormat(const wstring &timeStr) {
    const wstring trimmed = StringUtils::trim(timeStr);
    if (trimmed.size() != 5 || trimmed[2] != L':') {
        return false;
    }

    auto isAsciiDigit = [](wchar_t ch) { return ch >= L'0' && ch <= L'9'; };
    if (!isAsciiDigit(trimmed[0]) || !isAsciiDigit(trimmed[1]) ||
        !isAsciiDigit(trimmed[3]) || !isAsciiDigit(trimmed[4])) {
        return false;
    }

    const int hours = (trimmed[0] - L'0') * 10 + (trimmed[1] - L'0');
    const int minutes = (trimmed[3] - L'0') * 10 + (trimmed[4] - L'0');
    return hours >= 0 && hours <= 23 && minutes >= 0 && minutes <= 59;
}

bool ClinicalAnalysisLaboratory::areValidOperatingHours(const wstring &openingHour, const wstring &closingHour) {
    const wstring trimmedOpen = StringUtils::trim(openingHour);
    const wstring trimmedClose = StringUtils::trim(closingHour);
    if (!isValidTimeFormat(trimmedOpen) || !isValidTimeFormat(trimmedClose)) {
        return false;
    }

    const int openMinutes = ((trimmedOpen[0] - L'0') * 10 + (trimmedOpen[1] - L'0')) * 60 +
                            ((trimmedOpen[3] - L'0') * 10 + (trimmedOpen[4] - L'0'));
    const int closeMinutes = ((trimmedClose[0] - L'0') * 10 + (trimmedClose[1] - L'0')) * 60 +
                             ((trimmedClose[3] - L'0') * 10 + (trimmedClose[4] - L'0'));

    return closeMinutes > openMinutes;
}
