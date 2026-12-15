#ifndef LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYCONTROLLER_H
#define LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYCONTROLLER_H

#include <memory>
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/services/ClinicalAnalysisLaboratoryService.h"
#include "domain/shared/Result.h"

using namespace std;

class RegisterClinicalAnalysisLaboratoryController {
private:
    shared_ptr<ClinicalAnalysisLaboratoryService> service;

public:
    RegisterClinicalAnalysisLaboratoryController() = default;

    explicit RegisterClinicalAnalysisLaboratoryController(shared_ptr<ClinicalAnalysisLaboratoryService> service);

    Result registerLaboratory(const ClinicalAnalysisLaboratoryDTO &dto);
};

#endif // LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYCONTROLLER_H
