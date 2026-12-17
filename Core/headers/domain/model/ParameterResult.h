#ifndef LETI_ESOFT_26_27_B6_PARAMETERRESULT_H
#define LETI_ESOFT_26_27_B6_PARAMETERRESULT_H

#include <string>

using namespace std;

class ParameterResult {
private:
    wstring parameterCode;
    wstring parameterName;
    wstring value;
    wstring metric;
    wstring referenceRange;
    wstring recordedAt;

    void validate(const wstring &parameterCode,
                  const wstring &parameterName,
                  const wstring &value,
                  const wstring &metric,
                  const wstring &recordedAt) const;

public:
    ParameterResult(const wstring &parameterCode,
                    const wstring &parameterName,
                    const wstring &value,
                    const wstring &metric,
                    const wstring &referenceRange,
                    const wstring &recordedAt);

    const wstring &getParameterCode() const;
    const wstring &getParameterName() const;
    const wstring &getValue() const;
    const wstring &getMetric() const;
    const wstring &getReferenceRange() const;
    const wstring &getRecordedAt() const;

    wstring toFormattedString() const;
};

#endif // LETI_ESOFT_26_27_B6_PARAMETERRESULT_H