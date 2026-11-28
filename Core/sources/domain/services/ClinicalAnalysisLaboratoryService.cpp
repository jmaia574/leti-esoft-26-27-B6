#include "domain/services/ClinicalAnalysisLaboratoryService.h"

#include <stdexcept>
#include "domain/mappers/ClinicalAnalysisLaboratoryMapper.h"

ClinicalAnalysisLaboratoryService::ClinicalAnalysisLaboratoryService(
        shared_ptr<ClinicalAnalysisLaboratoryRepository> repo)
    : repo(std::move(repo)) {
    if (!this->repo) {
        throw invalid_argument("ClinicalAnalysisLaboratoryRepository cannot be null.");
    }
}

shared_ptr<ClinicalAnalysisLaboratory> ClinicalAnalysisLaboratoryService::create(
        const ClinicalAnalysisLaboratoryDTO &dto) {
    return ClinicalAnalysisLaboratoryMapper::toModel(dto);
}

Result ClinicalAnalysisLaboratoryService::validate(const shared_ptr<ClinicalAnalysisLaboratory> &obj) {
    if (!obj) {
        return Result::NOK(L"Clinical analysis laboratory object not provided.");
    }

    const optional<shared_ptr<ClinicalAnalysisLaboratory>> byCode = this->repo->getById(obj->getCode());
    if (byCode.has_value() && byCode.value() != obj) {
        return Result::NOK(L"A clinical analysis laboratory with the same Code already exists.");
    }

    const optional<shared_ptr<ClinicalAnalysisLaboratory>> byPhone = this->repo->getByPhoneNumber(obj->getPhoneNumber());
    if (byPhone.has_value() && byPhone.value() != obj) {
        return Result::NOK(L"A clinical analysis laboratory with the same Phone Number already exists.");
    }

    const optional<shared_ptr<ClinicalAnalysisLaboratory>> byEmail = this->repo->getByEmail(obj->getEmail());
    if (byEmail.has_value() && byEmail.value() != obj) {
        return Result::NOK(L"A clinical analysis laboratory with the same E-mail Address already exists.");
    }

    return Result::OK();
}

Result ClinicalAnalysisLaboratoryService::addOrUpdate(shared_ptr<ClinicalAnalysisLaboratory> obj) {
    Result validationResult = validate(obj);
    if (validationResult.isNOK()) {
        return validationResult;
    }
    return this->repo->save(obj);
}

optional<shared_ptr<ClinicalAnalysisLaboratory>> ClinicalAnalysisLaboratoryService::getByCode(const wstring &code) {
    return this->repo->getById(code);
}

list<shared_ptr<ClinicalAnalysisLaboratory>> ClinicalAnalysisLaboratoryService::getAll() {
    return this->repo->getAll();
}
