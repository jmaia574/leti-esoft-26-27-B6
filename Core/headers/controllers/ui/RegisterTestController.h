#ifndef LETI_ESOFT_26_27_B6_REGISTERTESTCONTROLLER_H
#define LETI_ESOFT_26_27_B6_REGISTERTESTCONTROLLER_H

#include <list>
#include <memory>
#include <string>
#include "controllers/ui/AuthController.h"
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/dto/TestTypeDTO.h"
#include "domain/dto/TestTypeParameterDTO.h"
#include "domain/dto/RegisteredTestDTO.h"
#include "domain/services/TestTypeService.h"
#include "domain/services/RegisteredTestService.h"
#include "domain/shared/Result.h"

using namespace std;

class RegisterTestController : public AuthController {
private:
    shared_ptr<TestTypeService> testTypeService;
    shared_ptr<RegisteredTestService> testService;
    shared_ptr<RegisteredTest> test;

public:
    explicit RegisterTestController(const wstring &userToken);

    bool identifyClient(const wstring &citizenCardNumber);
    list<ClinicalAnalysisLaboratoryDTO> getLaboratories();
    list<TestTypeDTO> getTestTypes();
    list<TestTypeParameterDTO> getParameters(const wstring &internalCode);
    bool createTest(const RegisteredTestDTO &dto);
    Result saveCreatedTest();
};

#endif // LETI_ESOFT_26_27_B6_REGISTERTESTCONTROLLER_H
