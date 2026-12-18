#include "domain/mappers/RegisteredTestMapper.h"
#include <stdexcept>

shared_ptr<RegisteredTest> RegisteredTestMapper::toModel(
    const wstring &testId,
    const RegisteredTestDTO &dto,
    const shared_ptr<Client> &client,
    const shared_ptr<ClinicalAnalysisLaboratory> &laboratory,
    const shared_ptr<TestType> &testType,
    const list<shared_ptr<TestTypeParameter>> &selectedParameters
) {
    return make_shared<RegisteredTest>(
        testId,
        client,
        laboratory,
        testType,
        selectedParameters,
        dto.prescriptionDate,
        dto.sampleCollectionDate
    );
}

EligibleRegisteredTestDTO RegisteredTestMapper::toDTO(
    const shared_ptr<RegisteredTest> &test
) {
    if (!test) {
        throw invalid_argument("Registered test cannot be null.");
    }

    const auto id = test->getId();
    const auto testId = id->getValue();

    const auto client = test->getClient();
    const auto clientName = client->getName();
    const auto citizenCardNumber = client->getCitizenCardNumber();

    const auto testType = test->getTestType();
    const auto testTypeDescription = testType->getCollectionMethodDescription();

    return EligibleRegisteredTestDTO(
        testId, clientName, citizenCardNumber, testTypeDescription
    );
}
