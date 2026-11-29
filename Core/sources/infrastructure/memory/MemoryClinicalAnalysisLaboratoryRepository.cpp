#include "infrastructure/memory/MemoryClinicalAnalysisLaboratoryRepository.h"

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
