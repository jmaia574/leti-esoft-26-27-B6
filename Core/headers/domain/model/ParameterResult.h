#ifndef LETI_ESOFT_26_27_B6_PARAMETERRESULT_H
#define LETI_ESOFT_26_27_B6_PARAMETERRESULT_H

#include <memory>
#include <optional>
#include <string>
#include "domain/parameter/Parameter.h"

using namespace std;

enum class ReferenceRangeStatus {
    NotApplicable,
    BelowReferenceRange,
    WithinReferenceRange,
    AboveReferenceRange
};

class ParameterResult {
private:
    wstring parameterCode;
    wstring parameterName;
    wstring value;
    wstring metric;
    wstring referenceRange;
    wstring recordedAt;
    ReferenceRangeStatus rangeStatus = ReferenceRangeStatus::NotApplicable;

    void validate(const wstring &parameterCode,
                  const wstring &parameterName,
                  const wstring &value,
                  const wstring &metric,
                  const wstring &recordedAt) const;

    void validateForParameter(const shared_ptr<Parameter> &parameter,
                              const wstring &value,
                              const wstring &recordedAt) const;

    static wstring formatReferenceRange(const Parameter &parameter);
    static ReferenceRangeStatus computeReferenceRangeStatus(const Parameter &parameter,
                                                            const wstring &value);

public:
    // Shared constructor used by US60 / US31 / Bootstrap
    ParameterResult(const wstring &parameterCode,
                    const wstring &parameterName,
                    const wstring &value,
                    const wstring &metric,
                    const wstring &referenceRange,
                    const wstring &recordedAt);

    // US50 domain constructor validating value against Parameter MetricType and timestamp invariants
    ParameterResult(const shared_ptr<Parameter> &parameter,
                    const wstring &value,
                    const wstring &recordedAt);

    const wstring &getParameterCode() const;
    const wstring &getParameterName() const;
    const wstring &getValue() const;
    const wstring &getMetric() const;
    const wstring &getReferenceRange() const;
    const wstring &getRecordedAt() const;

    bool hasParameterCode(const wstring &code) const;
    optional<double> getNumericValue() const;
    ReferenceRangeStatus getReferenceRangeStatus() const;
    wstring getReferenceRangeStatusText() const;

    wstring toFormattedString() const;

    static bool isValidValueForParameter(const Parameter &parameter, const wstring &value);
    static bool isValidTimestamp(const wstring &recordedAt);
    static bool isRecordedAtOnOrAfterDate(const wstring &recordedAt, const wstring &dateYmd);
};

#endif // LETI_ESOFT_26_27_B6_PARAMETERRESULT_H
