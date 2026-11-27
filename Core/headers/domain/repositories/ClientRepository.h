#ifndef LETI_ESOFT_26_27_B6_CLIENTREPOSITORY_H
#define LETI_ESOFT_26_27_B6_CLIENTREPOSITORY_H

#include <memory>
#include <optional>
#include <string>
#include "domain/repositories/Repository.h"
#include "domain/model/Client.h"
#include "domain/model/ClientId.h"

using namespace std;

class ClientRepository : virtual public Repository<Client, ClientId> {
public:
    ~ClientRepository() override = default;

    using Repository<Client, ClientId>::getById;

    virtual optional<shared_ptr<Client>> getById(const wstring &citizenCardNumber) = 0;

    virtual optional<shared_ptr<Client>> getByNhsNumber(const wstring &nhsNumber) = 0;

    virtual optional<shared_ptr<Client>> getByTaxIdentificationNumber(const wstring &taxIdentificationNumber) = 0;
};

#endif // LETI_ESOFT_26_27_B6_CLIENTREPOSITORY_H
