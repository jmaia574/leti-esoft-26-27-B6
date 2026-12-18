#include "controllers/ui/RegisterTestController.h"
#include "application/App.h"
#include "domain/mappers/ClinicalAnalysisLaboratoryMapper.h"
#include "domain/mappers/TestTypeMapper.h"
#include "domain/mappers/TestTypeParameterMapper.h"
#include <stdexcept>

RegisterTestController::RegisterTestController(const wstring &userToken)
    : AuthController(userToken) {
    if (!ensureUserHasRole(L"RECEPTIONIST")) {
        throw invalid_argument("Unauthorized role: Laboratory Receptionist authentication required.");
    }
}

bool RegisterTestController::identifyClient(const wstring &citizenCardNumber) {
    auto service = App::getInstance().getClientService();
    const auto client = service->getByCitizenCardNumber(citizenCardNumber);
    return client.has_value() && static_cast<bool>(*client);
}

list<ClinicalAnalysisLaboratoryDTO> RegisterTestController::getLaboratories() {
    auto service = App::getInstance().getClinicalAnalysisLaboratoryService();
    list<ClinicalAnalysisLaboratoryDTO> dtos;
    for (const auto &laboratory : service->getAll()) {
        dtos.push_back(ClinicalAnalysisLaboratoryMapper::toDTO(laboratory));
    }
    return dtos;
}

list<TestTypeDTO> RegisterTestController::getTestTypes() {
    if (!this->testTypeService) {
        this->testTypeService = App::getInstance().getTestTypeService();
    }
    list<TestTypeDTO> dtos;
    for (const auto &testType : this->testTypeService->getAll()) {
        dtos.push_back(TestTypeMapper::toDTO(testType));
    }
    return dtos;
}

list<TestTypeParameterDTO> RegisterTestController::getParameters(const wstring &internalCode) {
    if (!this->testTypeService) {
        this->testTypeService = App::getInstance().getTestTypeService();
    }
    list<TestTypeParameterDTO> dtos;
    for (const auto &parameter : this->testTypeService->getParameters(internalCode)) {
        dtos.push_back(TestTypeParameterMapper::toDTO(parameter));
    }
    return dtos;
}

bool RegisterTestController::createTest(const RegisteredTestDTO &dto) {
    // Discard any previous draft before attempting to create a new one.
    this->test.reset();
    if (!this->testService) {
        this->testService = App::getInstance().getRegisteredTestService();
    }
    try {
        this->test = this->testService->create(dto);
        return static_cast<bool>(this->test);
    } catch (const invalid_argument &) {
        return false;
    }
}

Result RegisterTestController::saveCreatedTest() {
    if (!this->test) {
        return Result::NOK(L"A test must be created first.");
    }
    Result result = this->testService->save(this->test);
    if (result.isOK()) {
        this->test.reset();
    }
    return result;
}
