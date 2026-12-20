#ifndef LETI_ESOFT_26_27_B6_PARAMETERRESULTDTO_H
#define LETI_ESOFT_26_27_B6_PARAMETERRESULTDTO_H

#include <string>

using namespace std;

/**
 * UI -> Domain Data Transfer Object carrying a single parameter result
 * entered by the Clinical Chemistry Technologist in US50.
 */
class ParameterResultDTO {
public:
    wstring parameterId;
    wstring value;
    wstring recordedAt;

    ParameterResultDTO() = default;

    ParameterResultDTO(const wstring &parameterId,
                       const wstring &value,
                       const wstring &recordedAt)
        : parameterId(parameterId),
          value(value),
          recordedAt(recordedAt) {}
};

#endif // LETI_ESOFT_26_27_B6_PARAMETERRESULTDTO_H
