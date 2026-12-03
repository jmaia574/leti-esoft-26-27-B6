#include "controllers/ui/RegisterClinicalAnalysisLaboratoryController.h"

#include <stdexcept>
#include "application/App.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"

RegisterClinicalAnalysisLaboratoryController::RegisterClinicalAnalysisLaboratoryController(const wstring &userToken)
    : AuthController(userToken) {
    if (!ensureUserHasRole(L"ADMIN")) {
        throw invalid_argument("Unauthorized role: Administrator authentication required.");
    }
}

RegisterClinicalAnalysisLaboratoryController::RegisterClinicalAnalysisLaboratoryController(
        const wstring &userToken,
        shared_ptr<ClinicalAnalysisLaboratoryService> service)
    : AuthController(userToken), service(std::move(service)) {
    if (!ensureUserHasRole(L"ADMIN")) {
        throw invalid_argument("Unauthorized role: Administrator authentication required.");
    }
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
