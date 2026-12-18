#ifndef LETI_ESOFT_26_27_B6_TESTFORANALYSISDTO_H
#define LETI_ESOFT_26_27_B6_TESTFORANALYSISDTO_H

#include <list>
#include <string>
#include <utility>
#include "domain/dto/TestParameterDTO.h"

using namespace std;

/**
 * Domain -> UI Data Transfer Object carrying the test summary and prescribed
 * parameters required by the Clinical Chemistry Technologist in US50.
 */
class TestForAnalysisDTO {
public:
    wstring testId;
    wstring clientName;
    wstring testTypeCode;
    wstring sampleCollectionDate;
    list<TestParameterDTO> parameters;
    bool analysisComplete = false;
    bool reportFinalized = false;

    TestForAnalysisDTO() = default;

    TestForAnalysisDTO(const wstring &testId,
                       const wstring &clientName,
                       const wstring &testTypeCode,
                       const wstring &sampleCollectionDate,
                       list<TestParameterDTO> parameters,
                       bool analysisComplete,
                       bool reportFinalized = false)
        : testId(testId),
          clientName(clientName),
          testTypeCode(testTypeCode),
          sampleCollectionDate(sampleCollectionDate),
          parameters(std::move(parameters)),
          analysisComplete(analysisComplete),
          reportFinalized(reportFinalized) {}
};

#endif // LETI_ESOFT_26_27_B6_TESTFORANALYSISDTO_H
