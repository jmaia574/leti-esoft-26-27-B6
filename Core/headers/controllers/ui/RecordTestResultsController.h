#ifndef LETI_ESOFT_26_27_B6_RECORDTESTRESULTSCONTROLLER_H
#define LETI_ESOFT_26_27_B6_RECORDTESTRESULTSCONTROLLER_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/dto/ParameterResultDTO.h"
#include "domain/dto/TestForAnalysisDTO.h"
#include "domain/services/ChemicalAnalysisService.h"
#include "domain/shared/Result.h"

using namespace std;

class RecordTestResultsController {
private:
    shared_ptr<ChemicalAnalysisService> service;

    shared_ptr<ChemicalAnalysisService> resolveService();

public:
    RecordTestResultsController() = default;

    explicit RecordTestResultsController(shared_ptr<ChemicalAnalysisService> service);

    optional<TestForAnalysisDTO> getTestBySampleBarcode(const wstring &sampleBarcode);

    Result recordTestResults(const wstring &sampleBarcode,
                             const list<ParameterResultDTO> &results);
};

#endif // LETI_ESOFT_26_27_B6_RECORDTESTRESULTSCONTROLLER_H
