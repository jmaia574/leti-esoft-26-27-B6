#include "infrastructure/memory/MemoryClientRepository.h"

Result MemoryClientRepository::save(shared_ptr<Client> obj) {
    if (!obj) {
        return Result::NOK(L"Client object not provided!");
    }

    if (!this->findObject(obj).has_value()) {
        if (this->getById(obj->getCitizenCardNumber()).has_value()) {
            return Result::NOK(L"A client with the same Citizen Card Number already exists.");
        }
        if (this->getByNhsNumber(obj->getNhsNumber()).has_value()) {
            return Result::NOK(L"A client with the same NHS Number already exists.");
        }
        if (this->getByTaxIdentificationNumber(obj->getTaxIdentificationNumber()).has_value()) {
            return Result::NOK(L"A client with the same Tax Identification Number (TIF) already exists.");
        }
        this->container.push_back(obj);
        return Result::OK();
    }

    // Object is already stored in memory; updating in-place requires no extra operation.
    return Result::OK();
}

optional<shared_ptr<Client>> MemoryClientRepository::getById(const wstring &citizenCardNumber) {
    for (const shared_ptr<Client> &obj : container) {
        if (obj->hasCitizenCardNumber(citizenCardNumber)) {
            return make_optional<shared_ptr<Client>>(obj);
        }
    }
    return nullopt;
}

optional<shared_ptr<Client>> MemoryClientRepository::getByNhsNumber(const wstring &nhsNumber) {
    for (const shared_ptr<Client> &obj : container) {
        if (obj->hasNhsNumber(nhsNumber)) {
            return make_optional<shared_ptr<Client>>(obj);
        }
    }
    return nullopt;
}

optional<shared_ptr<Client>> MemoryClientRepository::getByTaxIdentificationNumber(const wstring &taxIdentificationNumber) {
    for (const shared_ptr<Client> &obj : container) {
        if (obj->hasTaxIdentificationNumber(taxIdentificationNumber)) {
            return make_optional<shared_ptr<Client>>(obj);
        }
    }
    return nullopt;
}
