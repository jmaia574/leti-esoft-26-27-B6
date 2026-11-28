#include "domain/mappers/ClinicalAnalysisLaboratoryMapper.h"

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
