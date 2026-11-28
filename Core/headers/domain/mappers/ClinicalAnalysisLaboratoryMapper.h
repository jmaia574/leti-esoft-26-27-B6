#ifndef LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYMAPPER_H
#define LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYMAPPER_H

#include <memory>
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"

using namespace std;

class ClinicalAnalysisLaboratoryMapper {
public:
    static shared_ptr<ClinicalAnalysisLaboratory> toModel(const ClinicalAnalysisLaboratoryDTO &dto);
    static ClinicalAnalysisLaboratoryDTO toDTO(const ClinicalAnalysisLaboratory &lab);
};

#endif // LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYMAPPER_H
