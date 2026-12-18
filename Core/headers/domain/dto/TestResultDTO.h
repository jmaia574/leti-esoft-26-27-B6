#ifndef LETI_ESOFT_26_27_B6_TESTRESULTDTO_H
#define LETI_ESOFT_26_27_B6_TESTRESULTDTO_H

#include <list>
#include <string>

using namespace std;

/**
 * Consolidated Data Transfer Object (Domain -> UI) carrying the selected
 * completed test's sample collection date, formatted parameter results
 * (framed within reference values when defined), and Specialist Doctor
 * diagnosis report.
 */
class TestResultDTO {
public:
    wstring sampleCollectionDate;
    list<wstring> parameterResults;
    wstring diagnosis;
    wstring reportText;

    TestResultDTO() = default;

    TestResultDTO(const wstring &sampleCollectionDate,
                  const list<wstring> &parameterResults,
                  const wstring &diagnosis,
                  const wstring &reportText)
        : sampleCollectionDate(sampleCollectionDate),
          parameterResults(parameterResults),
          diagnosis(diagnosis),
          reportText(reportText) {}
};

#endif // LETI_ESOFT_26_27_B6_TESTRESULTDTO_H
