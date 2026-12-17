#include "domain/services/ClientService.h"

#include <stdexcept>
#include <utility>

#include "domain/mappers/ClientMapper.h"

using namespace std;

// =====================================================
// Constructor
// =====================================================

ClientService::ClientService(
    shared_ptr<ClientRepository> repo
) : repo(std::move(repo)) {

    if (!this->repo) {
        throw invalid_argument(
            "ClientRepository cannot be null."
        );
    }
}

// =====================================================
// US20 - Create Client
// =====================================================

shared_ptr<Client> ClientService::create(
    const ClientDTO &dto
) {
    return ClientMapper::toModel(dto);
}

// =====================================================
// US20 - Validate Client Uniqueness
// =====================================================

Result ClientService::validate(
    const shared_ptr<Client> &obj
) {

    if (!obj) {
        return Result::NOK(
            L"Client object not provided."
        );
    }

    const optional<shared_ptr<Client>> byCc =
        this->repo->getById(
            obj->getCitizenCardNumber()
        );

    if (byCc.has_value() && byCc.value() != obj) {
        return Result::NOK(
            L"A client with the same Citizen Card Number already exists."
        );
    }

    const optional<shared_ptr<Client>> byNhs =
        this->repo->getByNhsNumber(
            obj->getNhsNumber()
        );

    if (byNhs.has_value() && byNhs.value() != obj) {
        return Result::NOK(
            L"A client with the same NHS Number already exists."
        );
    }

    const optional<shared_ptr<Client>> byTif =
        this->repo->getByTaxIdentificationNumber(
            obj->getTaxIdentificationNumber()
        );

    if (byTif.has_value() && byTif.value() != obj) {
        return Result::NOK(
            L"A client with the same Tax Identification Number (TIF) already exists."
        );
    }

    return Result::OK();
}

// =====================================================
// US20 - Save Client
// =====================================================

Result ClientService::addOrUpdate(
    shared_ptr<Client> obj
) {

    Result validationResult = validate(obj);

    if (validationResult.isNOK()) {
        return validationResult;
    }

    return this->repo->save(obj);
}

// =====================================================
// Shared Queries
// =====================================================

optional<shared_ptr<Client>>
ClientService::getByCitizenCardNumber(
    const wstring &citizenCardNumber
) {
    return this->repo->getById(citizenCardNumber);
}

list<shared_ptr<Client>> ClientService::getAll() {
    return this->repo->getAll();
}

// =====================================================
// US30 - Update Client Personal Data
// =====================================================
//
// GRASP: Information Expert / High Cohesion
//
// The service coordinates the update operation,
// while the Client entity validates its own data
// and the repository manages persistence.
//
// Official identifiers are never modified.
//
// =====================================================

optional<ClientDTO> ClientService::getPersonalData(
    const wstring &citizenCardNumber
) {
    optional<shared_ptr<Client>> found =
        this->repo->getById(citizenCardNumber);

    if (!found.has_value() || !found.value()) {
        return nullopt;
    }

    return ClientMapper::toDTO(found.value());
}

Result ClientService::updatePersonalData(
    const wstring &citizenCardNumber,
    const ClientDTO &dto
) {

    // Find the registered client.

    optional<shared_ptr<Client>> found =
        this->repo->getById(citizenCardNumber);

    if (!found.has_value() || !found.value()) {
        return Result::NOK(
            L"Client not found."
        );
    }

    shared_ptr<Client> client = found.value();

    // Keep the original values in case saving fails.

    const wstring originalName = client->getName();
    const wstring originalBirthDate = client->getBirthDate();
    const wstring originalSex = client->getSex();
    const wstring originalPhone = client->getPhoneNumber();
    const wstring originalEmail = client->getEmail();

    // Apply only the editable fields.
    // Client validates all inputs before mutation.

    Result updateResult =
        ClientMapper::updateModel(client, dto);

    if (updateResult.isNOK()) {
        return updateResult;
    }

    // Store the updated client.

    try {
        Result saveResult = this->repo->save(client);

        if (saveResult.isNOK()) {

            // Restore the original in-memory values.

            client->updatePersonalData(
                originalName,
                originalBirthDate,
                originalSex,
                originalPhone,
                originalEmail
            );

            return saveResult;
        }

        return Result::OK();

    } catch (...) {

        // Restore the original in-memory values
        // if the repository throws an exception.

        client->updatePersonalData(
            originalName,
            originalBirthDate,
            originalSex,
            originalPhone,
            originalEmail
        );

        throw;
    }
}