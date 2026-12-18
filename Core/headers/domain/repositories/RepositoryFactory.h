#ifndef LETI_ESOFT_26_27_B6_REPOSITORYFACTORY_H
#define LETI_ESOFT_26_27_B6_REPOSITORYFACTORY_H

#include <memory>
#include "domain/repositories/ClientRepository.h"
#include "domain/repositories/ClinicalAnalysisLaboratoryRepository.h"
#include "domain/repositories/TestTypeRepository.h"
#include "domain/repositories/RegisteredTestRepository.h"

using namespace std;

/**
 * Abstract Factory interface ensuring that all repositories belong to the same
 * persistence family (e.g., in-memory, MSSQLServer, Oracle).
 */
class RepositoryFactory {
public:
    virtual ~RepositoryFactory() = default;

    virtual shared_ptr<ClientRepository> getClientRepository() = 0;

    virtual shared_ptr<ClinicalAnalysisLaboratoryRepository> getClinicalAnalysisLaboratoryRepository() = 0;

    virtual shared_ptr<TestTypeRepository> getTestTypeRepository() = 0;

    virtual shared_ptr<RegisteredTestRepository> getRegisteredTestRepository() = 0;
};

#endif // LETI_ESOFT_26_27_B6_REPOSITORYFACTORY_H