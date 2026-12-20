#ifndef LETI_ESOFT_26_27_B6_TESTPARAMETERDTO_H
#define LETI_ESOFT_26_27_B6_TESTPARAMETERDTO_H

#include <optional>
#include <string>

using namespace std;

/**
 * Domain -> UI Data Transfer Object describing a single prescribed parameter
 * of a RegisteredTest along with its reference range and current recording state.
 */
class TestParameterDTO {
public:
    wstring parameterId;
    wstring parameterName;
    wstring metric;
    bool isNumeric = false;
    optional<double> minimumReferenceValue;
    optional<double> maximumReferenceValue;
    bool alreadyRecorded = false;
    wstring recordedValue;
    wstring recordedAt;
    wstring referenceRangeStatus;

    TestParameterDTO() = default;

    TestParameterDTO(const wstring &parameterId,
                     const wstring &parameterName,
                     const wstring &metric,
                     bool isNumeric,
                     optional<double> minimumReferenceValue,
                     optional<double> maximumReferenceValue,
                     bool alreadyRecorded = false,
                     const wstring &recordedValue = L"",
                     const wstring &recordedAt = L"",
                     const wstring &referenceRangeStatus = L"N/A")
        : parameterId(parameterId),
          parameterName(parameterName),
          metric(metric),
          isNumeric(isNumeric),
          minimumReferenceValue(minimumReferenceValue),
          maximumReferenceValue(maximumReferenceValue),
          alreadyRecorded(alreadyRecorded),
          recordedValue(recordedValue),
          recordedAt(recordedAt),
          referenceRangeStatus(referenceRangeStatus) {}
};

#endif // LETI_ESOFT_26_27_B6_TESTPARAMETERDTO_H
