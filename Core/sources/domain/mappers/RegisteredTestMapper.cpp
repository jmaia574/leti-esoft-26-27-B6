#include "domain/mappers/RegisteredTestMapper.h"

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