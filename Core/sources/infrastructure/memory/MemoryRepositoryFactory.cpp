#include "infrastructure/memory/MemoryRepositoryFactory.h"

shared_ptr<ClientRepository> MemoryRepositoryFactory::getClientRepository() {
    return this->clients;
}
