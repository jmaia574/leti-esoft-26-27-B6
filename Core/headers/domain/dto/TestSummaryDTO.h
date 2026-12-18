#ifndef LETI_ESOFT_26_27_B6_TESTSUMMARYDTO_H
#define LETI_ESOFT_26_27_B6_TESTSUMMARYDTO_H

#include <string>

using namespace std;

/**
 * Lightweight Data Transfer Object (Domain -> UI) carrying the summary
 * attributes needed to list and select a Client's completed tests.
 */
class TestSummaryDTO {
public:
    wstring testId;
    wstring testTypeCode;
    wstring sampleCollectionDate;

    TestSummaryDTO() = default;

    TestSummaryDTO(const wstring &testId,
                   const wstring &testTypeCode,
                   const wstring &sampleCollectionDate)
        : testId(testId),
          testTypeCode(testTypeCode),
          sampleCollectionDate(sampleCollectionDate) {}
};

#endif // LETI_ESOFT_26_27_B6_TESTSUMMARYDTO_H
