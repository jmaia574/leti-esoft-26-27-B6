#ifndef LETI_ESOFT_26_27_B6_REPORT_H
#define LETI_ESOFT_26_27_B6_REPORT_H

#include <string>
#include "domain/model/Diagnosis.h"

using namespace std;

class Report {
private:
    Diagnosis diagnosis;
    wstring text;
    wstring createdAt;

    void validate(const wstring &text, const wstring &createdAt) const;

public:
    Report(const wstring &diagnosisDescription,
           const wstring &text,
           const wstring &createdAt);

    const Diagnosis &getDiagnosis() const;
    const wstring &getDiagnosisDescription() const;
    const wstring &getText() const;
    const wstring &getCreatedAt() const;

    static bool isValidText(const wstring &text);
    static bool isValidCreatedAt(const wstring &createdAt);
    static wstring currentTimestamp();
};

#endif // LETI_ESOFT_26_27_B6_REPORT_H