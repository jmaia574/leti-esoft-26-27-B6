#ifndef LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYCONTROLLER_H
#define LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYCONTROLLER_H

#include <memory>
#include <string>
#include "controllers/ui/AuthController.h"
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/services/ClinicalAnalysisLaboratoryService.h"
#include "domain/shared/Result.h"

using namespace std;

class RegisterClinicalAnalysisLaboratoryController : public AuthController {
private:
    shared_ptr<ClinicalAnalysisLaboratoryService> service;

    shared_ptr<ClinicalAnalysisLaboratoryService> resolveService();

public:
    explicit RegisterClinicalAnalysisLaboratoryController(const wstring &userToken);

    RegisterClinicalAnalysisLaboratoryController(const wstring &userToken,
                                                 shared_ptr<ClinicalAnalysisLaboratoryService> service);

    Result registerLaboratory(const ClinicalAnalysisLaboratoryDTO &dto);
};

#endif // LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYCONTROLLER_H
