#include "controllers/ui/RecordTestResultsController.h"

#include <stdexcept>
#include <utility>
#include "application/App.h"

RecordTestResultsController::RecordTestResultsController(
        shared_ptr<ChemicalAnalysisService> service)
    : service(std::move(service)) {
    if (!this->service) {
        throw invalid_argument("ChemicalAnalysisService cannot be null.");
    }
}

shared_ptr<ChemicalAnalysisService> RecordTestResultsController::resolveService() {
    if (!this->service) {
        App &app = App::getInstance();
        this->service = app.getChemicalAnalysisService();
    }
    return this->service;
}

optional<TestForAnalysisDTO>
RecordTestResultsController::getTestBySampleBarcode(const wstring &sampleBarcode) {
    shared_ptr<ChemicalAnalysisService> activeService = resolveService();
    return activeService->getTestBySampleBarcode(sampleBarcode);
}

Result RecordTestResultsController::recordTestResults(const wstring &sampleBarcode,
                                                      const list<ParameterResultDTO> &results) {
    shared_ptr<ChemicalAnalysisService> activeService = resolveService();
    return activeService->recordTestResults(sampleBarcode, results);
}
