#include "application/App.h"

#include "application/ConfigFileReader.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"

App::App() {
    ConfigFileReader reader;
    ConfigObject cfg = reader.read_config("config.ini");
    this->repoFactory = this->createRepositoryFactory(cfg.persistenceMode);
}

App &App::getInstance() {
    static App app;
    return app;
}

shared_ptr<RepositoryFactory> App::createRepositoryFactory(const wstring &persistenceMode) {
    // Currently, the concrete available implementation is MemoryRepositoryFactory.
    // Future persistence mechanisms (e.g., MSSQLServer, Oracle) can be plugged in here
    // by evaluating persistenceMode without impacting domain services or controllers.
    (void) persistenceMode;
    return make_shared<MemoryRepositoryFactory>();
}

TestTypeContainer &App::getTestTypeContainer() {
    return this->testTypeContainer;
}

shared_ptr<ClinicalAnalysisLaboratoryService> App::getClinicalAnalysisLaboratoryService() {
    return make_shared<ClinicalAnalysisLaboratoryService>(
            this->repoFactory->getClinicalAnalysisLaboratoryRepository()
    );
}

shared_ptr<ClientService> App::getClientService() {
    return make_shared<ClientService>(this->repoFactory->getClientRepository());
}
