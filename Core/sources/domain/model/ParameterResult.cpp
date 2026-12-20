#include "domain/model/ParameterResult.h"

#include <cmath>
#include <ctime>
#include <iomanip>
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

wstring formatDoubleCompact(double val) {
    wostringstream oss;
    oss << fixed << setprecision(2) << val;
    wstring s = oss.str();
    while (s.size() > 1 && s.back() == L'0' && s[s.size() - 2] != L'.') {
        s.pop_back();
    }
    return s;
}

} // namespace

ParameterResult::ParameterResult(const wstring &parameterCode,
                                 const wstring &parameterName,
                                 const wstring &value,
                                 const wstring &metric,
                                 const wstring &referenceRange,
                                 const wstring &recordedAt) {
    const wstring trimmedCode = StringUtils::trim(parameterCode);
    const wstring trimmedName = StringUtils::trim(parameterName);
    const wstring trimmedValue = StringUtils::trim(value);
    const wstring trimmedMetric = StringUtils::trim(metric);
    const wstring trimmedRange = StringUtils::trim(referenceRange);
    const wstring trimmedRecordedAt = StringUtils::trim(recordedAt);

    validate(trimmedCode, trimmedName, trimmedValue, trimmedMetric, trimmedRecordedAt);

    this->parameterCode = trimmedCode;
    this->parameterName = trimmedName;
    this->value = trimmedValue;
    this->metric = trimmedMetric;
    this->referenceRange = trimmedRange;
    this->recordedAt = trimmedRecordedAt;
    this->rangeStatus = ReferenceRangeStatus::NotApplicable;
}

ParameterResult::ParameterResult(const shared_ptr<Parameter> &parameter,
                                 const wstring &value,
                                 const wstring &recordedAt) {
    const wstring trimmedValue = StringUtils::trim(value);
    const wstring trimmedRecordedAt = StringUtils::trim(recordedAt);

    validateForParameter(parameter, trimmedValue, trimmedRecordedAt);

    this->parameterCode = parameter->getID();
    this->parameterName = parameter->getName();
    this->value = trimmedValue;
    this->metric = parameter->getMetric();
    this->referenceRange = formatReferenceRange(*parameter);
    this->recordedAt = trimmedRecordedAt;
    this->rangeStatus = computeReferenceRangeStatus(*parameter, trimmedValue);
}

void ParameterResult::validate(const wstring &parameterCode,
                               const wstring &parameterName,
                               const wstring &value,
                               const wstring &metric,
                               const wstring &recordedAt) const {
    if (parameterCode.empty() || parameterName.empty() || value.empty() ||
        metric.empty() || recordedAt.empty()) {
        throw invalid_argument(
            "ParameterResult requires parameterCode, parameterName, value, metric, and recordedAt."
        );
    }
}

void ParameterResult::validateForParameter(const shared_ptr<Parameter> &parameter,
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

wstring ParameterResult::formatReferenceRange(const Parameter &parameter) {
    if (parameter.getMetricType() != MetricType::Numeric) {
        return L"";
    }
    const optional<double> minRef = parameter.getMinimumReferenceValue();
    const optional<double> maxRef = parameter.getMaximumReferenceValue();
    if (!minRef.has_value() || !maxRef.has_value()) {
        return L"";
    }
    return formatDoubleCompact(minRef.value()) + L" - " + formatDoubleCompact(maxRef.value());
}

ReferenceRangeStatus ParameterResult::computeReferenceRangeStatus(const Parameter &parameter,
                                                                  const wstring &value) {
    if (parameter.getMetricType() != MetricType::Numeric) {
        return ReferenceRangeStatus::NotApplicable;
    }
    const optional<double> minRef = parameter.getMinimumReferenceValue();
    const optional<double> maxRef = parameter.getMaximumReferenceValue();
    const optional<double> numericVal = parseFiniteDouble(value);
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

const wstring &ParameterResult::getParameterCode() const {
    return this->parameterCode;
}

const wstring &ParameterResult::getParameterName() const {
    return this->parameterName;
}

const wstring &ParameterResult::getValue() const {
    return this->value;
}

const wstring &ParameterResult::getMetric() const {
    return this->metric;
}

const wstring &ParameterResult::getReferenceRange() const {
    return this->referenceRange;
}

const wstring &ParameterResult::getRecordedAt() const {
    return this->recordedAt;
}

bool ParameterResult::hasParameterCode(const wstring &code) const {
    return this->parameterCode == StringUtils::trim(code);
}

optional<double> ParameterResult::getNumericValue() const {
    return parseFiniteDouble(this->value);
}

ReferenceRangeStatus ParameterResult::getReferenceRangeStatus() const {
    return this->rangeStatus;
}

wstring ParameterResult::getReferenceRangeStatusText() const {
    switch (this->rangeStatus) {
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

wstring ParameterResult::toFormattedString() const {
    wstring formatted = this->parameterCode + L" - " + this->parameterName +
                        L": " + this->value + L" " + this->metric;
    if (!this->referenceRange.empty()) {
        formatted += L" (Ref: " + this->referenceRange + L")";
    }
    formatted += L" [" + this->recordedAt + L"]";
    return formatted;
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
    return trimmedTs.substr(0, 10) >= trimmedDate;
}
