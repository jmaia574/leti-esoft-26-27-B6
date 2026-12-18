#include "controllers/ui/CreateDiagnosisReportController.h"

#include <stdexcept>
#include <utility>
#include "application/App.h"

CreateDiagnosisReportController::CreateDiagnosisReportController(
    shared_ptr<DiagnosisReportService> service
) : service(std::move(service)) {
    if (!this->service) {
        throw invalid_argument("DiagnosisReportService cannot be null.");
    }
}

shared_ptr<DiagnosisReportService>
CreateDiagnosisReportController::resolveService() {
    if (!this->service) {
        App &app = App::getInstance();
        this->service = app.getDiagnosisReportService();
    }
    return this->service;
}

list<TestForDiagnosisDTO>
CreateDiagnosisReportController::getTestsPendingDiagnosis() {
    shared_ptr<DiagnosisReportService> activeService = resolveService();
    return activeService->getTestsPendingDiagnosis();
}

optional<TestForDiagnosisDTO>
CreateDiagnosisReportController::getTestDetails(const wstring &testId) {
    shared_ptr<DiagnosisReportService> activeService = resolveService();
    return activeService->getTestForDiagnosis(testId);
}

Result CreateDiagnosisReportController::createDiagnosisAndReport(
    const ReportDTO &dto
) {
    shared_ptr<DiagnosisReportService> activeService = resolveService();
    return activeService->createDiagnosisAndReport(dto);
}