#include "domain/model/Client.h"

#include <ctime>
#include <cwctype>
#include <stdexcept>
#include "domain/shared/StringUtils.h"

namespace {

bool isAllAsciiDigits(const wstring &value) {
    if (value.empty()) {
        return false;
    }

    for (wchar_t ch : value) {
        if (ch < L'0' || ch > L'9') {
            return false;
        }
    }

    return true;
}

bool isAsciiAlpha(wchar_t ch) {
    return (ch >= L'a' && ch <= L'z') ||
           (ch >= L'A' && ch <= L'Z');
}

wstring toLowerAscii(const wstring &value) {
    wstring result = value;

    for (wchar_t &ch : result) {
        if (ch >= L'A' && ch <= L'Z') {
            ch = static_cast<wchar_t>(ch - L'A' + L'a');
        }
    }

    return result;
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) ||
           (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    static const int days[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (month < 1 || month > 12) {
        return 0;
    }

    if (month == 2 && isLeapYear(year)) {
        return 29;
    }

    return days[month - 1];
}

} // namespace


// =====================================================
// Client Constructor - US20
// =====================================================

Client::Client(const wstring &name,
               const wstring &citizenCardNumber,
               const wstring &nhsNumber,
               const wstring &birthDate,
               const wstring &sex,
               const wstring &taxIdentificationNumber,
               const wstring &phoneNumber,
               const wstring &email)
    : Entity<ClientId>(make_shared<ClientId>(citizenCardNumber)) {

    const wstring trimmedName = StringUtils::trim(name);
    const wstring trimmedNhs = StringUtils::trim(nhsNumber);
    const wstring trimmedBirthDate = StringUtils::trim(birthDate);
    const wstring trimmedSex = StringUtils::trim(sex);
    const wstring trimmedTif = StringUtils::trim(taxIdentificationNumber);
    const wstring trimmedPhone = StringUtils::trim(phoneNumber);
    const wstring trimmedEmail = StringUtils::trim(email);

    validate(
        trimmedName,
        trimmedNhs,
        trimmedBirthDate,
        trimmedSex,
        trimmedTif,
        trimmedPhone,
        trimmedEmail
    );

    this->name = trimmedName;
    this->nhsNumber = trimmedNhs;
    this->birthDate = trimmedBirthDate;
    this->sex = normalizeSex(trimmedSex);
    this->taxIdentificationNumber = trimmedTif;
    this->phoneNumber = trimmedPhone;
    this->email = trimmedEmail;
}


// =====================================================
// Client Validation - US20
// =====================================================

void Client::validate(const wstring &name,
                      const wstring &nhsNumber,
                      const wstring &birthDate,
                      const wstring &sex,
                      const wstring &taxIdentificationNumber,
                      const wstring &phoneNumber,
                      const wstring &email) const {

    if (!isValidName(name)) {
        throw invalid_argument(
            "Invalid client name: must be non-empty and at most 80 characters."
        );
    }

    if (!isValidNhsNumber(nhsNumber)) {
        throw invalid_argument(
            "Invalid NHS number: must consist of exactly 10 digits."
        );
    }

    if (!isValidBirthDate(birthDate)) {
        throw invalid_argument(
            "Invalid date of birth: must be a valid past/present date in YYYY-MM-DD format."
        );
    }

    if (!isValidSex(sex)) {
        throw invalid_argument(
            "Invalid sex: must be empty, Male, Female, Other, or Prefer not to say."
        );
    }

    if (!isValidTaxIdentificationNumber(taxIdentificationNumber)) {
        throw invalid_argument(
            "Invalid Tax Identification Number (TIF): must consist of 9 to 10 digits."
        );
    }

    if (!isValidPhoneNumber(phoneNumber)) {
        throw invalid_argument(
            "Invalid phone number: must consist of 9 to 15 digits."
        );
    }

    if (!isValidEmail(email)) {
        throw invalid_argument(
            "Invalid e-mail address format."
        );
    }
}


// =====================================================
// Normalize Sex
// =====================================================

wstring Client::normalizeSex(const wstring &sex) {
    const wstring lower = toLowerAscii(StringUtils::trim(sex));

    if (lower.empty()) {
        return L"";
    }

    if (lower == L"male") {
        return L"Male";
    }

    if (lower == L"female") {
        return L"Female";
    }

    if (lower == L"other") {
        return L"Other";
    }

    if (lower == L"prefer not to say") {
        return L"Prefer not to say";
    }

    return StringUtils::trim(sex);
}


// =====================================================
// Getters
// =====================================================

const wstring &Client::getName() const {
    return this->name;
}

const wstring &Client::getCitizenCardNumber() const {
    return this->id->getValue();
}

const wstring &Client::getNhsNumber() const {
    return this->nhsNumber;
}

const wstring &Client::getBirthDate() const {
    return this->birthDate;
}

const wstring &Client::getSex() const {
    return this->sex;
}

const wstring &Client::getTaxIdentificationNumber() const {
    return this->taxIdentificationNumber;
}

const wstring &Client::getPhoneNumber() const {
    return this->phoneNumber;
}

const wstring &Client::getEmail() const {
    return this->email;
}


// =====================================================
// Client Identification
// =====================================================

bool Client::hasCitizenCardNumber(
    const wstring &citizenCardNumber
) const {
    return this->id->getValue() ==
           StringUtils::trim(citizenCardNumber);
}

bool Client::hasNhsNumber(
    const wstring &nhsNumber
) const {
    return this->nhsNumber ==
           StringUtils::trim(nhsNumber);
}

bool Client::hasTaxIdentificationNumber(
    const wstring &taxIdentificationNumber
) const {
    return this->taxIdentificationNumber ==
           StringUtils::trim(taxIdentificationNumber);
}


// =====================================================
// US30 - Update Client Personal Data
// =====================================================
//
// GRASP: Information Expert
//
// The Client entity owns its personal data and is
// responsible for validating changes to that data.
//
// All input fields are validated before modifying
// any attribute, preventing partial updates caused
// by invalid input.
//
// Official identifiers remain unchanged.
//
// =====================================================

Result Client::validatePersonalData(
    const wstring &name,
    const wstring &birthDate,
    const wstring &sex,
    const wstring &phoneNumber,
    const wstring &email
) const {
    if (!isValidName(name)) {
        return Result::NOK(
            L"Invalid client name: must be non-empty and at most 80 characters."
        );
    }

    if (!isValidBirthDate(birthDate)) {
        return Result::NOK(
            L"Invalid date of birth: must be a valid past/present date in YYYY-MM-DD format."
        );
    }

    if (!isValidSex(sex)) {
        return Result::NOK(
            L"Invalid sex: must be empty, Male, Female, Other, or Prefer not to say."
        );
    }

    if (!isValidPhoneNumber(phoneNumber)) {
        return Result::NOK(
            L"Invalid phone number: must consist of 9 to 15 digits."
        );
    }

    if (!isValidEmail(email)) {
        return Result::NOK(
            L"Invalid e-mail address format."
        );
    }

    return Result::OK();
}

Result Client::updatePersonalData(
    const wstring &newName,
    const wstring &newBirthDate,
    const wstring &newSex,
    const wstring &newPhoneNumber,
    const wstring &newEmail
) {

    const wstring trimmedName =
        StringUtils::trim(newName);

    const wstring trimmedBirthDate =
        StringUtils::trim(newBirthDate);

    const wstring trimmedSex =
        StringUtils::trim(newSex);

    const wstring trimmedPhone =
        StringUtils::trim(newPhoneNumber);

    const wstring trimmedEmail =
        StringUtils::trim(newEmail);

    // Validate all fields inside the domain entity before making changes.

    const Result validationResult = validatePersonalData(
        trimmedName,
        trimmedBirthDate,
        trimmedSex,
        trimmedPhone,
        trimmedEmail
    );

    if (validationResult.isNOK()) {
        return validationResult;
    }

    // Apply changes only after all validations succeed.

    this->name = trimmedName;
    this->birthDate = trimmedBirthDate;
    this->sex = normalizeSex(trimmedSex);
    this->phoneNumber = trimmedPhone;
    this->email = trimmedEmail;

    // Citizen Card Number, NHS Number and TIF
    // are deliberately not modified.

    return Result::OK();
}


// =====================================================
// Individual Validation Methods
// =====================================================

bool Client::isValidName(const wstring &name) {
    const wstring trimmed = StringUtils::trim(name);

    return !trimmed.empty() &&
           trimmed.length() <= 80;
}

bool Client::isValidCitizenCardNumber(
    const wstring &citizenCardNumber
) {
    return ClientId::isValidCitizenCardNumber(
        citizenCardNumber
    );
}

bool Client::isValidNhsNumber(const wstring &nhsNumber) {
    const wstring trimmed = StringUtils::trim(nhsNumber);

    return trimmed.length() == 10 &&
           isAllAsciiDigits(trimmed);
}

bool Client::isValidBirthDate(const wstring &birthDate) {
    const wstring trimmed = StringUtils::trim(birthDate);

    if (trimmed.length() != 10 ||
        trimmed[4] != L'-' ||
        trimmed[7] != L'-') {
        return false;
    }

    const wstring yearStr = trimmed.substr(0, 4);
    const wstring monthStr = trimmed.substr(5, 2);
    const wstring dayStr = trimmed.substr(8, 2);

    if (!isAllAsciiDigits(yearStr) ||
        !isAllAsciiDigits(monthStr) ||
        !isAllAsciiDigits(dayStr)) {
        return false;
    }

    const int year = stoi(yearStr);
    const int month = stoi(monthStr);
    const int day = stoi(dayStr);

    if (month < 1 || month > 12) {
        return false;
    }

    const int maxDay = daysInMonth(year, month);

    if (day < 1 || day > maxDay) {
        return false;
    }

    const time_t now = time(nullptr);
    const tm *localNow = localtime(&now);

    if (localNow == nullptr) {
        return false;
    }

    const int currentYear = localNow->tm_year + 1900;
    const int currentMonth = localNow->tm_mon + 1;
    const int currentDay = localNow->tm_mday;

    // Future dates are not permitted.

    if (year > currentYear ||
        (year == currentYear && month > currentMonth) ||
        (year == currentYear &&
         month == currentMonth &&
         day > currentDay)) {
        return false;
    }

    // Dates older than 150 years are not permitted.

    const int minYear = currentYear - 150;

    if (year < minYear ||
        (year == minYear && month < currentMonth) ||
        (year == minYear &&
         month == currentMonth &&
         day < currentDay)) {
        return false;
    }

    return true;
}

bool Client::isValidSex(const wstring &sex) {
    const wstring lower =
        toLowerAscii(StringUtils::trim(sex));

    return lower.empty() ||
           lower == L"male" ||
           lower == L"female" ||
           lower == L"other" ||
           lower == L"prefer not to say";
}

bool Client::isValidTaxIdentificationNumber(
    const wstring &taxIdentificationNumber
) {
    const wstring trimmed =
        StringUtils::trim(taxIdentificationNumber);

    return (trimmed.length() == 9 ||
            trimmed.length() == 10) &&
           isAllAsciiDigits(trimmed);
}

bool Client::isValidPhoneNumber(
    const wstring &phoneNumber
) {
    const wstring trimmed =
        StringUtils::trim(phoneNumber);

    return trimmed.length() >= 9 &&
           trimmed.length() <= 15 &&
           isAllAsciiDigits(trimmed);
}

bool Client::isValidEmail(const wstring &email) {
    const wstring trimmed = StringUtils::trim(email);

    if (trimmed.empty() || trimmed.length() > 254) {
        return false;
    }

    for (wchar_t ch : trimmed) {
        if (iswspace(ch)) {
            return false;
        }
    }

    const size_t atPos = trimmed.find(L'@');

    if (atPos == wstring::npos ||
        atPos == 0 ||
        atPos == trimmed.length() - 1) {
        return false;
    }

    if (trimmed.find(L'@', atPos + 1) !=
        wstring::npos) {
        return false;
    }

    const wstring local = trimmed.substr(0, atPos);
    const wstring domain = trimmed.substr(atPos + 1);

    if (local.front() == L'.' ||
        local.back() == L'.' ||
        local.find(L"..") != wstring::npos) {
        return false;
    }

    if (domain.front() == L'.' ||
        domain.back() == L'.' ||
        domain.find(L"..") != wstring::npos) {
        return false;
    }

    const size_t lastDot = domain.rfind(L'.');

    if (lastDot == wstring::npos ||
        lastDot == 0 ||
        lastDot == domain.length() - 1) {
        return false;
    }

    const wstring tld = domain.substr(lastDot + 1);

    if (tld.length() < 2) {
        return false;
    }

    for (wchar_t ch : tld) {
        if (!isAsciiAlpha(ch)) {
            return false;
        }
    }

    return true;
}