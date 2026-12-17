#include "domain/model/Report.h"

#include <ctime>
#include <iomanip>
#include <locale>
#include <sstream>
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

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

} // namespace

Report::Report(const wstring &diagnosisDescription,
               const wstring &text,
               const wstring &createdAt)
    : diagnosis(diagnosisDescription) {
    const wstring trimmedText = StringUtils::trim(text);
    const wstring trimmedCreatedAt = StringUtils::trim(createdAt).empty()
        ? currentTimestamp()
        : StringUtils::trim(createdAt);

    validate(trimmedText, trimmedCreatedAt);

    this->text = trimmedText;
    this->createdAt = trimmedCreatedAt;
}

void Report::validate(const wstring &text, const wstring &createdAt) const {
    if (!isValidText(text)) {
        throw invalid_argument(
            "Invalid report text: must be non-empty and at most 2000 characters."
        );
    }

    if (!isValidCreatedAt(createdAt)) {
        throw invalid_argument(
            "Invalid report timestamp: must follow YYYY-MM-DD HH:MM format."
        );
    }
}

const Diagnosis &Report::getDiagnosis() const {
    return this->diagnosis;
}

const wstring &Report::getDiagnosisDescription() const {
    return this->diagnosis.getDescription();
}

const wstring &Report::getText() const {
    return this->text;
}

const wstring &Report::getCreatedAt() const {
    return this->createdAt;
}

bool Report::isValidText(const wstring &text) {
    const wstring trimmed = StringUtils::trim(text);
    return !trimmed.empty() && trimmed.length() <= 2000;
}

bool Report::isValidCreatedAt(const wstring &createdAt) {
    const wstring trimmed = StringUtils::trim(createdAt);
    // Expected format: YYYY-MM-DD HH:MM (16 characters)
    if (trimmed.length() != 16 ||
        trimmed[4] != L'-' ||
        trimmed[7] != L'-' ||
        trimmed[10] != L' ' ||
        trimmed[13] != L':') {
        return false;
    }

    const wstring yearStr = trimmed.substr(0, 4);
    const wstring monthStr = trimmed.substr(5, 2);
    const wstring dayStr = trimmed.substr(8, 2);
    const wstring hourStr = trimmed.substr(11, 2);
    const wstring minuteStr = trimmed.substr(14, 2);

    if (!isAllAsciiDigits(yearStr) ||
        !isAllAsciiDigits(monthStr) ||
        !isAllAsciiDigits(dayStr) ||
        !isAllAsciiDigits(hourStr) ||
        !isAllAsciiDigits(minuteStr)) {
        return false;
    }

    const int year = stoi(yearStr);
    const int month = stoi(monthStr);
    const int day = stoi(dayStr);
    const int hour = stoi(hourStr);
    const int minute = stoi(minuteStr);

    if (year < 1900 || month < 1 || month > 12) {
        return false;
    }

    if (day < 1 || day > daysInMonth(year, month)) {
        return false;
    }

    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}

wstring Report::currentTimestamp() {
    const time_t now = time(nullptr);
    const tm *localNow = localtime(&now);
    if (localNow == nullptr) {
        return L"2026-01-01 00:00";
    }

    wostringstream stream;
    stream.imbue(std::locale::classic());
    stream << setfill(L'0')
           << setw(4) << (localNow->tm_year + 1900) << L'-'
           << setw(2) << (localNow->tm_mon + 1) << L'-'
           << setw(2) << localNow->tm_mday << L' '
           << setw(2) << localNow->tm_hour << L':'
           << setw(2) << localNow->tm_min;
    return stream.str();
}