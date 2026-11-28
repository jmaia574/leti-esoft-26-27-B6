#include "infrastructure/memory/MemoryClinicalAnalysisLaboratoryRepository.h"

Result MemoryClinicalAnalysisLaboratoryRepository::save(shared_ptr<ClinicalAnalysisLaboratory> obj) {
    if (!obj) {
        return Result::NOK(L"Clinical analysis laboratory object not provided!");
    }

    if (!this->findObject(obj).has_value()) {
        if (this->getById(obj->getCode()).has_value()) {
            return Result::NOK(L"A clinical analysis laboratory with the same Code already exists.");
        }
        if (this->getByPhoneNumber(obj->getPhoneNumber()).has_value()) {
            return Result::NOK(L"A clinical analysis laboratory with the same Phone Number already exists.");
        }
        if (this->getByEmail(obj->getEmail()).has_value()) {
            return Result::NOK(L"A clinical analysis laboratory with the same E-mail Address already exists.");
        }
        this->container.push_back(obj);
        return Result::OK();
    }

    // Object is already stored in memory; updating in-place requires no extra operation.
    return Result::OK();
}

optional<shared_ptr<ClinicalAnalysisLaboratory>> MemoryClinicalAnalysisLaboratoryRepository::getById(
        const wstring &code) {
    for (const shared_ptr<ClinicalAnalysisLaboratory> &obj : container) {
        if (obj->hasCode(code)) {
            return make_optional<shared_ptr<ClinicalAnalysisLaboratory>>(obj);
        }
    }
    return nullopt;
}

optional<shared_ptr<ClinicalAnalysisLaboratory>> MemoryClinicalAnalysisLaboratoryRepository::getByPhoneNumber(
        const wstring &phoneNumber) {
    for (const shared_ptr<ClinicalAnalysisLaboratory> &obj : container) {
        if (obj->hasPhoneNumber(phoneNumber)) {
            return make_optional<shared_ptr<ClinicalAnalysisLaboratory>>(obj);
        }
    }
    return nullopt;
}

optional<shared_ptr<ClinicalAnalysisLaboratory>> MemoryClinicalAnalysisLaboratoryRepository::getByEmail(
        const wstring &email) {
    for (const shared_ptr<ClinicalAnalysisLaboratory> &obj : container) {
        if (obj->hasEmail(email)) {
            return make_optional<shared_ptr<ClinicalAnalysisLaboratory>>(obj);
        }
    }
    return nullopt;
}
