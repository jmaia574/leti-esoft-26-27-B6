#ifndef LETI_ESOFT_26_27_B6_CLIENTSERVICE_H
#define LETI_ESOFT_26_27_B6_CLIENTSERVICE_H

#include <list>
#include <memory>
#include <optional>
#include <string>

#include "domain/dto/ClientDTO.h"
#include "domain/model/Client.h"
#include "domain/repositories/ClientRepository.h"
#include "domain/shared/Result.h"

using namespace std;

class ClientService {
private:
    shared_ptr<ClientRepository> repo;

    Result validate(const shared_ptr<Client> &obj);

public:
    explicit ClientService(shared_ptr<ClientRepository> repo);
    virtual ~ClientService() = default;

    // =====================================================
    // US20 - Register Client
    // =====================================================

    virtual shared_ptr<Client> create(const ClientDTO &dto);

    virtual Result addOrUpdate(shared_ptr<Client> obj);

    // =====================================================
    // Shared Queries
    // =====================================================

    virtual optional<shared_ptr<Client>> getByCitizenCardNumber(
        const wstring &citizenCardNumber
    );

    virtual list<shared_ptr<Client>> getAll();

    // =====================================================
    // US30 - Update Client Personal Data
    // =====================================================

    virtual optional<ClientDTO> getPersonalData(
        const wstring &citizenCardNumber
    );

    virtual Result updatePersonalData(
        const wstring &citizenCardNumber,
        const ClientDTO &dto
    );
};

#endif // LETI_ESOFT_26_27_B6_CLIENTSERVICE_H