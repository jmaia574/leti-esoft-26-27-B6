#include "application/App.h"

#include <algorithm>
#include <stdexcept>
#include "application/ConfigFileReader.h"
#include "domain/shared/StringUtils.h"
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
    wstring mode = StringUtils::trim(persistenceMode);
    transform(mode.begin(), mode.end(), mode.begin(), [](wchar_t ch) {
        return (ch >= L'A' && ch <= L'Z') ? static_cast<wchar_t>(ch - L'A' + L'a') : ch;
    });

    if (mode.empty() || mode == L"memory") {
        return make_shared<MemoryRepositoryFactory>();
    }

    throw invalid_argument("Unsupported persistence mode configured in config.ini.");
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

shared_ptr<ChemicalAnalysisService> App::getChemicalAnalysisService() {
    return make_shared<ChemicalAnalysisService>(
            this->repoFactory->getRegisteredTestRepository()
    );
}
