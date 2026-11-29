#include "domain/mappers/ClinicalAnalysisLaboratoryMapper.h"

#include <stdexcept>

shared_ptr<ClinicalAnalysisLaboratory> ClinicalAnalysisLaboratoryMapper::toModel(
        const ClinicalAnalysisLaboratoryDTO &dto) {
    return make_shared<ClinicalAnalysisLaboratory>(
            dto.code,
            dto.address,
            dto.phoneNumber,
            dto.email,
            dto.openingHour,
            dto.closingHour
    );
}

ClinicalAnalysisLaboratoryDTO ClinicalAnalysisLaboratoryMapper::toDTO(
        const ClinicalAnalysisLaboratory &lab) {
    return ClinicalAnalysisLaboratoryDTO(
            lab.getCode(),
            lab.getAddress(),
            lab.getPhoneNumber(),
            lab.getEmail(),
            lab.getOpeningHour(),
            lab.getClosingHour()
    );
}

ClinicalAnalysisLaboratoryDTO ClinicalAnalysisLaboratoryMapper::toDTO(
        const shared_ptr<ClinicalAnalysisLaboratory> &lab) {
    if (!lab) {
        throw invalid_argument("Clinical analysis laboratory cannot be null.");
    }
    return toDTO(*lab);
}

list<ClinicalAnalysisLaboratoryDTO> ClinicalAnalysisLaboratoryMapper::toDTO(
        const list<shared_ptr<ClinicalAnalysisLaboratory>> &labs) {
    list<ClinicalAnalysisLaboratoryDTO> dtos;
    for (const shared_ptr<ClinicalAnalysisLaboratory> &lab : labs) {
        dtos.push_back(toDTO(lab));
    }
    return dtos;
}
