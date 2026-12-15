#include "controllers/ui/RegisterClinicalAnalysisLaboratoryController.h"

#include <stdexcept>
#include "application/App.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"

RegisterClinicalAnalysisLaboratoryController::RegisterClinicalAnalysisLaboratoryController(
        shared_ptr<ClinicalAnalysisLaboratoryService> service)
    : service(std::move(service)) {
    if (!this->service) {
        throw invalid_argument("ClinicalAnalysisLaboratoryService cannot be null.");
    }
}

Result RegisterClinicalAnalysisLaboratoryController::registerLaboratory(const ClinicalAnalysisLaboratoryDTO &dto) {
    if (!this->service) {
        App &app = App::getInstance();
        this->service = app.getClinicalAnalysisLaboratoryService();
    }
    shared_ptr<ClinicalAnalysisLaboratory> laboratory = this->service->create(dto);
    return this->service->addOrUpdate(laboratory);
}
