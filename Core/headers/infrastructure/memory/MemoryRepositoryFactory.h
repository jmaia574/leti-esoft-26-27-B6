#ifndef LETI_ESOFT_26_27_B6_MEMORYREPOSITORYFACTORY_H
#define LETI_ESOFT_26_27_B6_MEMORYREPOSITORYFACTORY_H

#include <memory>
#include "domain/repositories/RepositoryFactory.h"
#include "infrastructure/memory/MemoryClientRepository.h"
#include "infrastructure/memory/MemoryClinicalAnalysisLaboratoryRepository.h"
#include "infrastructure/memory/MemoryTestTypeRepository.h"
#include "infrastructure/memory/MemoryRegisteredTestRepository.h"

using namespace std;

class MemoryRepositoryFactory : public RepositoryFactory {
private:
    shared_ptr<ClientRepository> clients =
            make_shared<MemoryClientRepository>();

    shared_ptr<ClinicalAnalysisLaboratoryRepository> laboratories =
            make_shared<MemoryClinicalAnalysisLaboratoryRepository>();

    shared_ptr<TestTypeRepository> testTypes =
            make_shared<MemoryTestTypeRepository>();

    shared_ptr<RegisteredTestRepository> registeredTests =
            make_shared<MemoryRegisteredTestRepository>();

public:
    MemoryRepositoryFactory() = default;
    ~MemoryRepositoryFactory() override = default;

    shared_ptr<ClientRepository> getClientRepository() override;

    shared_ptr<ClinicalAnalysisLaboratoryRepository> getClinicalAnalysisLaboratoryRepository() override;

    shared_ptr<TestTypeRepository> getTestTypeRepository() override;

    shared_ptr<RegisteredTestRepository> getRegisteredTestRepository() override;
};

#endif // LETI_ESOFT_26_27_B6_MEMORYREPOSITORYFACTORY_H