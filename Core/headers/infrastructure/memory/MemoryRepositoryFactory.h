#ifndef LETI_ESOFT_26_27_B6_MEMORYREPOSITORYFACTORY_H
#define LETI_ESOFT_26_27_B6_MEMORYREPOSITORYFACTORY_H

#include <memory>
#include "domain/repositories/RepositoryFactory.h"
#include "infrastructure/memory/MemoryClientRepository.h"
#include "infrastructure/memory/MemoryClinicalAnalysisLaboratoryRepository.h"

using namespace std;

class MemoryRepositoryFactory : public RepositoryFactory {
private:
    shared_ptr<ClientRepository> clients = make_shared<MemoryClientRepository>();
    shared_ptr<ClinicalAnalysisLaboratoryRepository> laboratories =
            make_shared<MemoryClinicalAnalysisLaboratoryRepository>();

public:
    MemoryRepositoryFactory() = default;
    ~MemoryRepositoryFactory() override = default;

    shared_ptr<ClientRepository> getClientRepository() override;

    shared_ptr<ClinicalAnalysisLaboratoryRepository> getClinicalAnalysisLaboratoryRepository() override;
};

#endif // LETI_ESOFT_26_27_B6_MEMORYREPOSITORYFACTORY_H
