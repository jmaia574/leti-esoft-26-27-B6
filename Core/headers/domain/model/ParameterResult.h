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
    shared_ptr<Parameter> parameter;
    wstring value;
    wstring recordedAt;

    void validate(const shared_ptr<Parameter> &parameter,
                  const wstring &value,
                  const wstring &recordedAt) const;

public:
    ParameterResult(shared_ptr<Parameter> parameter,
                    const wstring &value,
                    const wstring &recordedAt);

    shared_ptr<Parameter> getParameter() const;
    const wstring &getParameterId() const;
    const wstring &getValue() const;
    optional<double> getNumericValue() const;
    const wstring &getRecordedAt() const;

    bool hasParameterId(const wstring &parameterId) const;

    ReferenceRangeStatus evaluateReferenceRange() const;
    wstring getReferenceRangeStatusText() const;

    static bool isValidTimestamp(const wstring &recordedAt);
    static bool isValidValueForParameter(const Parameter &parameter, const wstring &value);
    static bool isRecordedAtOnOrAfterDate(const wstring &recordedAt, const wstring &dateYmd);
};

#endif // LETI_ESOFT_26_27_B6_PARAMETERRESULT_H
