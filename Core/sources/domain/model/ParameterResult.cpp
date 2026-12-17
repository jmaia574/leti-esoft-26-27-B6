#include "domain/model/ParameterResult.h"

#include <stdexcept>
#include "domain/shared/StringUtils.h"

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

wstring ParameterResult::toFormattedString() const {
    wstring formatted = this->parameterCode + L" - " + this->parameterName +
                        L": " + this->value + L" " + this->metric;
    if (!this->referenceRange.empty()) {
        formatted += L" (Ref: " + this->referenceRange + L")";
    }
    formatted += L" [" + this->recordedAt + L"]";
    return formatted;
}