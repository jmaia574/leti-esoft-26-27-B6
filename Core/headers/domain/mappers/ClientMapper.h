#ifndef LETI_ESOFT_26_27_B6_CLIENTMAPPER_H
#define LETI_ESOFT_26_27_B6_CLIENTMAPPER_H

#include <list>
#include <memory>

#include "domain/dto/ClientDTO.h"
#include "domain/model/Client.h"
#include "domain/shared/Result.h"

using namespace std;

class ClientMapper {
public:

    // US20 - Convert DTO to Domain Model
    static shared_ptr<Client> toModel(const ClientDTO &dto);

    // US30 - Convert Domain Model to DTO
    static ClientDTO toDTO(const shared_ptr<Client> &client);

    static list<ClientDTO> toDTO(
        const list<shared_ptr<Client>> &clients
    );

    // US30 - Update Existing Client
    static Result updateModel(
        const shared_ptr<Client> &client,
        const ClientDTO &dto
    );
};

#endif // LETI_ESOFT_26_27_B6_CLIENTMAPPER_H