#include "controllers/ui/RecordSamplesController.h"
#include "application/App.h"
#include "domain/mappers/RegisteredTestMapper.h"
#include <stdexcept>

RecordSamplesController::RecordSamplesController(const wstring &userToken)
    : AuthController(userToken) {
    if (!ensureUserHasRole(L"MEDICAL_LAB_TECHNICIAN")) {
        throw invalid_argument("Unauthorized role: Medical Lab Technician authentication required.");
    }
}

list<EligibleRegisteredTestDTO> RecordSamplesController::getEligibleTests() {
    const wstring laboratoryCode = getCurrentLaboratoryCode();

    if (!this->testService) {
        this->testService = App::getInstance().getRegisteredTestService();
    }

    const auto eligibleTests = this->testService->getEligibleTests(laboratoryCode);
    list<EligibleRegisteredTestDTO> eligibleTestDTOs;
    for (const auto &test : eligibleTests) {
        eligibleTestDTOs.push_back(RegisteredTestMapper::toDTO(test));
    }
    return eligibleTestDTOs;
}

Result RecordSamplesController::recordSamples(const wstring &testId, int numberOfSamples) {
    const wstring employeeId = getAuthenticatedEmployeeId();
    const wstring laboratoryCode = getCurrentLaboratoryCode();

    if (!this->testService) {
        this->testService = App::getInstance().getRegisteredTestService();
    }

    return this->testService->recordSamples(testId, numberOfSamples, employeeId, laboratoryCode);
}
