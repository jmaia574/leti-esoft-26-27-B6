#include "domain/model/ParameterResult.h"

#include <cmath>
#include <ctime>
#include <sstream>
#include <stdexcept>
#include <utility>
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

optional<double> parseFiniteDouble(const wstring &text) {
    const wstring trimmed = StringUtils::trim(text);
    if (trimmed.empty()) {
        return nullopt;
    }
    wistringstream stream(trimmed);
    double parsed = 0.0;
    stream >> parsed;
    if (stream.fail()) {
        return nullopt;
    }
    stream >> ws;
    if (!stream.eof() || !isfinite(parsed)) {
        return nullopt;
    }
    return parsed;
}

} // namespace

ParameterResult::ParameterResult(shared_ptr<Parameter> parameter,
                                 const wstring &value,
                                 const wstring &recordedAt) {
    const wstring trimmedValue = StringUtils::trim(value);
    const wstring trimmedRecordedAt = StringUtils::trim(recordedAt);

    validate(parameter, trimmedValue, trimmedRecordedAt);

    this->parameter = std::move(parameter);
    this->value = trimmedValue;
    this->recordedAt = trimmedRecordedAt;
}

void ParameterResult::validate(const shared_ptr<Parameter> &parameter,
                               const wstring &value,
                               const wstring &recordedAt) const {
    if (!parameter) {
        throw invalid_argument("Parameter cannot be null.");
    }

    if (!isValidValueForParameter(*parameter, value)) {
        if (parameter->getMetricType() == MetricType::Numeric) {
            throw invalid_argument(
                "Invalid numeric parameter value: must be a valid finite number."
            );
        }
        throw invalid_argument(
            "Invalid qualitative parameter value: must be non-empty and at most 100 characters."
        );
    }

    if (!isValidTimestamp(recordedAt)) {
        throw invalid_argument(
            "Invalid analysis date and time: must be a valid non-future timestamp in YYYY-MM-DD HH:MM format."
        );
    }
}

shared_ptr<Parameter> ParameterResult::getParameter() const {
    return this->parameter;
}

const wstring &ParameterResult::getParameterId() const {
    return this->parameter->getID();
}

const wstring &ParameterResult::getValue() const {
    return this->value;
}

optional<double> ParameterResult::getNumericValue() const {
    if (this->parameter->getMetricType() != MetricType::Numeric) {
        return nullopt;
    }
    return parseFiniteDouble(this->value);
}

const wstring &ParameterResult::getRecordedAt() const {
    return this->recordedAt;
}

bool ParameterResult::hasParameterId(const wstring &parameterId) const {
    return this->parameter->getID() == StringUtils::trim(parameterId);
}

ReferenceRangeStatus ParameterResult::evaluateReferenceRange() const {
    if (this->parameter->getMetricType() != MetricType::Numeric) {
        return ReferenceRangeStatus::NotApplicable;
    }
    const optional<double> minRef = this->parameter->getMinimumReferenceValue();
    const optional<double> maxRef = this->parameter->getMaximumReferenceValue();
    const optional<double> numericVal = getNumericValue();

    if (!minRef.has_value() || !maxRef.has_value() || !numericVal.has_value()) {
        return ReferenceRangeStatus::NotApplicable;
    }
    if (numericVal.value() < minRef.value()) {
        return ReferenceRangeStatus::BelowReferenceRange;
    }
    if (numericVal.value() > maxRef.value()) {
        return ReferenceRangeStatus::AboveReferenceRange;
    }
    return ReferenceRangeStatus::WithinReferenceRange;
}

wstring ParameterResult::getReferenceRangeStatusText() const {
    switch (evaluateReferenceRange()) {
        case ReferenceRangeStatus::BelowReferenceRange:
            return L"Below Reference Range";
        case ReferenceRangeStatus::WithinReferenceRange:
            return L"Within Reference Range";
        case ReferenceRangeStatus::AboveReferenceRange:
            return L"Above Reference Range";
        case ReferenceRangeStatus::NotApplicable:
        default:
            return L"N/A";
    }
}

bool ParameterResult::isValidValueForParameter(const Parameter &parameter, const wstring &value) {
    const wstring trimmed = StringUtils::trim(value);
    if (trimmed.empty()) {
        return false;
    }
    if (parameter.getMetricType() == MetricType::Numeric) {
        return parseFiniteDouble(trimmed).has_value();
    }
    return trimmed.length() <= 100;
}

bool ParameterResult::isValidTimestamp(const wstring &recordedAt) {
    const wstring trimmed = StringUtils::trim(recordedAt);
    // Expected exact format: YYYY-MM-DD HH:MM (16 characters)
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
    const int maxDay = daysInMonth(year, month);
    if (day < 1 || day > maxDay) {
        return false;
    }
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        return false;
    }

    const time_t now = time(nullptr);
    const tm *localNow = localtime(&now);
    if (localNow == nullptr) {
        return false;
    }

    const int curYear = localNow->tm_year + 1900;
    const int curMonth = localNow->tm_mon + 1;
    const int curDay = localNow->tm_mday;
    const int curHour = localNow->tm_hour;
    const int curMinute = localNow->tm_min;

    if (year > curYear) return false;
    if (year == curYear && month > curMonth) return false;
    if (year == curYear && month == curMonth && day > curDay) return false;
    if (year == curYear && month == curMonth && day == curDay && hour > curHour) return false;
    if (year == curYear && month == curMonth && day == curDay && hour == curHour && minute > curMinute) return false;

    return true;
}

bool ParameterResult::isRecordedAtOnOrAfterDate(const wstring &recordedAt, const wstring &dateYmd) {
    const wstring trimmedTs = StringUtils::trim(recordedAt);
    const wstring trimmedDate = StringUtils::trim(dateYmd);
    if (trimmedTs.length() < 10 || trimmedDate.length() != 10) {
        return false;
    }
    // ISO-8601 YYYY-MM-DD lexicographical comparison matches chronological order.
    return trimmedTs.substr(0, 10) >= trimmedDate;
}
