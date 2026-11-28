#include "domain/mappers/ClientMapper.h"

#include <stdexcept>

using namespace std;

// =====================================================
// US20 - Convert DTO into Client Domain Model
// =====================================================

shared_ptr<Client> ClientMapper::toModel(
    const ClientDTO &dto
) {
    return make_shared<Client>(
        dto.name,
        dto.citizenCardNumber,
        dto.nhsNumber,
        dto.birthDate,
        dto.sex,
        dto.taxIdentificationNumber,
        dto.phoneNumber,
        dto.email
    );
}

// =====================================================
// US30 - Convert Client Domain Model into DTO
// =====================================================

ClientDTO ClientMapper::toDTO(
    const shared_ptr<Client> &client
) {
    if (!client) {
        throw invalid_argument(
            "Client cannot be null when converting to ClientDTO."
        );
    }

    return ClientDTO(
        client->getName(),
        client->getCitizenCardNumber(),
        client->getNhsNumber(),
        client->getBirthDate(),
        client->getSex(),
        client->getTaxIdentificationNumber(),
        client->getPhoneNumber(),
        client->getEmail()
    );
}

// =====================================================
// US30 - Convert a Collection of Clients into DTOs
// =====================================================

list<ClientDTO> ClientMapper::toDTO(
    const list<shared_ptr<Client>> &clients
) {
    list<ClientDTO> result;

    for (const shared_ptr<Client> &client : clients) {
        if (client) {
            result.push_back(toDTO(client));
        }
    }

    return result;
}

// =====================================================
// US30 - Update Existing Client Using DTO
// =====================================================

Result ClientMapper::updateModel(
    const shared_ptr<Client> &client,
    const ClientDTO &dto
) {
    if (!client) {
        return Result::NOK(
            L"Client object not provided."
        );
    }

    // Only editable personal data is transferred.
    // Official identifiers remain unchanged.

    return client->updatePersonalData(
        dto.name,
        dto.birthDate,
        dto.sex,
        dto.phoneNumber,
        dto.email
    );
}