#include "controllers/ui/RegisterClinicalAnalysisLaboratoryController.h"

#include <stdexcept>
#include "application/App.h"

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

shared_ptr<ClinicalAnalysisLaboratoryService> RegisterClinicalAnalysisLaboratoryController::resolveService() {
    if (!this->service) {
        App &app = App::getInstance();
        this->service = app.getClinicalAnalysisLaboratoryService();
    }
    return this->service;
}

#include "domain/model/ClinicalAnalysisLaboratory.h"

Result RegisterClinicalAnalysisLaboratoryController::registerLaboratory(const ClinicalAnalysisLaboratoryDTO &dto) {
    shared_ptr<ClinicalAnalysisLaboratoryService> activeService = resolveService();
    shared_ptr<ClinicalAnalysisLaboratory> laboratory = activeService->create(dto);
    return activeService->addOrUpdate(laboratory);
}
