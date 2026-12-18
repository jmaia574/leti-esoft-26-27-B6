#include "infrastructure/memory/MemoryRepositoryFactory.h"

shared_ptr<ClientRepository>
MemoryRepositoryFactory::getClientRepository() {
    return this->clients;
}

shared_ptr<ClinicalAnalysisLaboratoryRepository>
MemoryRepositoryFactory::getClinicalAnalysisLaboratoryRepository() {
    return this->laboratories;
}

shared_ptr<TestTypeRepository>
MemoryRepositoryFactory::getTestTypeRepository() {
    return this->testTypes;
}

shared_ptr<RegisteredTestRepository>
MemoryRepositoryFactory::getRegisteredTestRepository() {
    return this->registeredTests;
}