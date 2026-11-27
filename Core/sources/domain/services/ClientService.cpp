#include "domain/services/ClientService.h"

#include <stdexcept>
#include "domain/mappers/ClientMapper.h"

ClientService::ClientService(shared_ptr<ClientRepository> repo) : repo(std::move(repo)) {
    if (!this->repo) {
        throw invalid_argument("ClientRepository cannot be null.");
    }
}

shared_ptr<Client> ClientService::create(const ClientDTO &dto) {
    return ClientMapper::toModel(dto);
}

Result ClientService::validate(const shared_ptr<Client> &obj) {
    if (!obj) {
        return Result::NOK(L"Client object not provided.");
    }

    const optional<shared_ptr<Client>> byCc = this->repo->getById(obj->getCitizenCardNumber());
    if (byCc.has_value() && byCc.value() != obj) {
        return Result::NOK(L"A client with the same Citizen Card Number already exists.");
    }

    const optional<shared_ptr<Client>> byNhs = this->repo->getByNhsNumber(obj->getNhsNumber());
    if (byNhs.has_value() && byNhs.value() != obj) {
        return Result::NOK(L"A client with the same NHS Number already exists.");
    }

    const optional<shared_ptr<Client>> byTif = this->repo->getByTaxIdentificationNumber(obj->getTaxIdentificationNumber());
    if (byTif.has_value() && byTif.value() != obj) {
        return Result::NOK(L"A client with the same Tax Identification Number (TIF) already exists.");
    }

    return Result::OK();
}

Result ClientService::addOrUpdate(shared_ptr<Client> obj) {
    Result validationResult = validate(obj);
    if (validationResult.isNOK()) {
        return validationResult;
    }
    return this->repo->save(obj);
}

optional<shared_ptr<Client>> ClientService::getByCitizenCardNumber(const wstring &citizenCardNumber) {
    return this->repo->getById(citizenCardNumber);
}

list<shared_ptr<Client>> ClientService::getAll() {
    return this->repo->getAll();
}
