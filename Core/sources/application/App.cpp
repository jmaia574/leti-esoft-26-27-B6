#include "application/App.h"

#include <algorithm>
#include <stdexcept>
#include "application/ConfigFileReader.h"
#include "domain/shared/StringUtils.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"
#include "infrastructure/barcode/SimulatedBarcodeGenerator.h"
#include "infrastructure/notification/SimulatedNotificationService.h"

App::App() : barcodeGenerator(make_shared<SimulatedBarcodeGenerator>()) {
    ConfigFileReader reader;
    ConfigObject cfg = reader.read_config("config.ini");
    this->repoFactory = this->createRepositoryFactory(cfg.persistenceMode);
    this->notificationService = make_shared<SimulatedNotificationService>();
}

App &App::getInstance() {
    static App app;
    return app;
}

shared_ptr<RepositoryFactory> App::createRepositoryFactory(const wstring &persistenceMode) {
    wstring mode = StringUtils::trim(persistenceMode);
    transform(mode.begin(), mode.end(), mode.begin(), [](wchar_t ch) {
        return (ch >= L'A' && ch <= L'Z') ? static_cast<wchar_t>(ch - L'A' + L'a') : ch;
    });

    if (mode.empty() || mode == L"memory") {
        return make_shared<MemoryRepositoryFactory>();
    }

    throw invalid_argument("Unsupported persistence mode configured in config.ini.");
}

shared_ptr<ClinicalAnalysisLaboratoryService> App::getClinicalAnalysisLaboratoryService() {
    return make_shared<ClinicalAnalysisLaboratoryService>(
            this->repoFactory->getClinicalAnalysisLaboratoryRepository()
    );
}

shared_ptr<ClientService> App::getClientService() {
    return make_shared<ClientService>(this->repoFactory->getClientRepository());
}

shared_ptr<TestTypeService> App::getTestTypeService() {
    return make_shared<TestTypeService>(this->repoFactory->getTestTypeRepository());
}

shared_ptr<RegisteredTestService> App::getRegisteredTestService() {
    return make_shared<RegisteredTestService>(
        this->repoFactory->getClientRepository(),
        this->repoFactory->getClinicalAnalysisLaboratoryRepository(),
        this->repoFactory->getTestTypeRepository(),
        this->repoFactory->getRegisteredTestRepository(),
        this->barcodeGenerator
    );
}

shared_ptr<ChemicalAnalysisService> App::getChemicalAnalysisService() {
    return make_shared<ChemicalAnalysisService>(
        this->repoFactory->getRegisteredTestRepository()
    );
}

shared_ptr<DiagnosisReportService> App::getDiagnosisReportService() {
    return make_shared<DiagnosisReportService>(
        this->repoFactory->getRegisteredTestRepository(),
        this->notificationService
    );
}