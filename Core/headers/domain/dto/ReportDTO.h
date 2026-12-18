#ifndef LETI_ESOFT_26_27_B6_REPORTDTO_H
#define LETI_ESOFT_26_27_B6_REPORTDTO_H

#include <string>

using namespace std;

class ReportDTO {
public:
    wstring testId;
    wstring diagnosis;
    wstring reportText;
    wstring createdAt;

    ReportDTO() = default;

    ReportDTO(const wstring &testId,
              const wstring &diagnosis,
              const wstring &reportText,
              const wstring &createdAt = L"")
        : testId(testId),
          diagnosis(diagnosis),
          reportText(reportText),
          createdAt(createdAt) {
    }
};

#endif // LETI_ESOFT_26_27_B6_REPORTDTO_H