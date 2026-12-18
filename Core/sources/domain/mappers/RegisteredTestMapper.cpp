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

list<TestSummaryDTO> RegisteredTestMapper::toSummaryDTO(
    const list<shared_ptr<RegisteredTest>> &tests
) {
    list<TestSummaryDTO> dtos;
    for (const shared_ptr<RegisteredTest> &test : tests) {
        if (!test) {
            continue;
        }
        dtos.emplace_back(
            test->getTestId(),
            test->getTestTypeCode(),
            test->getSampleCollectionDate()
        );
    }
    return dtos;
}

TestResultDTO RegisteredTestMapper::toResultDTO(
    const shared_ptr<RegisteredTest> &test
) {
    if (!test || !test->hasReport() || !test->getReport()) {
        throw invalid_argument(
            "RegisteredTest must be non-null and have a Specialist Doctor report."
        );
    }

    list<wstring> formattedResults;
    for (const ParameterResult &paramResult : test->getParameterResults()) {
        formattedResults.push_back(paramResult.toFormattedString());
    }

    const shared_ptr<Report> report = test->getReport();

    return TestResultDTO(
        test->getSampleCollectionDate(),
        formattedResults,
        report->getDiagnosisDescription(),
        report->getText()
    );
}