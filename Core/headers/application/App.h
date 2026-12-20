#ifndef LETI_ESOFT_26_27_B6_APP_H
#define LETI_ESOFT_26_27_B6_APP_H

#include <memory>
#include <string>
#include "domain/repositories/RepositoryFactory.h"
#include "domain/services/ChemicalAnalysisService.h"
#include "domain/services/ClientService.h"
#include "domain/services/ClinicalAnalysisLaboratoryService.h"
#include "domain/services/DiagnosisReportService.h"
#include "domain/services/NotificationService.h"
#include "domain/services/RegisteredTestService.h"
#include "domain/services/TestTypeService.h"

using namespace std;

/**
 * Application Singleton acting as the global access point exclusively for Controllers
 * to obtain domain services backed by the configured RepositoryFactory.
 */
class App {
private:
    shared_ptr<RepositoryFactory> repoFactory;
    shared_ptr<BarcodeGenerator> barcodeGenerator;
    shared_ptr<NotificationService> notificationService;

    App();
    ~App() = default;

    shared_ptr<RepositoryFactory> createRepositoryFactory(const wstring &persistenceMode);

public:
    App(const App &) = delete;
    App &operator=(const App &) = delete;

    static App &getInstance();

    // Sprint 3 (US14, US20, US21 & US30) - Repository & Service Architecture
    shared_ptr<ClinicalAnalysisLaboratoryService> getClinicalAnalysisLaboratoryService();
    shared_ptr<ClientService> getClientService();
    shared_ptr<TestTypeService> getTestTypeService();
    shared_ptr<RegisteredTestService> getRegisteredTestService();

    // Sprint 4 (US50 & US60) - Chemical Analysis, Diagnosis and Report
    shared_ptr<ChemicalAnalysisService> getChemicalAnalysisService();
    shared_ptr<DiagnosisReportService> getDiagnosisReportService();
};

#endif // LETI_ESOFT_26_27_B6_APP_H