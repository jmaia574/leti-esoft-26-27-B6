#ifndef LETI_ESOFT_26_27_B6_MEMORYCLIENTREPOSITORY_H
#define LETI_ESOFT_26_27_B6_MEMORYCLIENTREPOSITORY_H

#include <memory>
#include <optional>
#include <string>
#include "domain/model/Client.h"
#include "domain/repositories/ClientRepository.h"
#include "infrastructure/memory/MemoryRepository.h"

using namespace std;

class MemoryClientRepository : public ClientRepository, public MemoryRepository<Client, ClientId> {
public:
    MemoryClientRepository() = default;
    ~MemoryClientRepository() override = default;

    using MemoryRepository<Client, ClientId>::getById;

    Result save(shared_ptr<Client> obj) override;

    optional<shared_ptr<Client>> getById(const wstring &citizenCardNumber) override;

    optional<shared_ptr<Client>> getByNhsNumber(const wstring &nhsNumber) override;

    optional<shared_ptr<Client>> getByTaxIdentificationNumber(const wstring &taxIdentificationNumber) override;
};

#endif // LETI_ESOFT_26_27_B6_MEMORYCLIENTREPOSITORY_H
