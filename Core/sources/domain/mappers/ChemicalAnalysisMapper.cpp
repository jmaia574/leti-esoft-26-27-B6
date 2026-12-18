#include "domain/mappers/ChemicalAnalysisMapper.h"

#include <list>
#include <optional>
#include <stdexcept>
#include "domain/dto/TestParameterDTO.h"
#include "domain/model/ChemicalAnalysis.h"

TestForAnalysisDTO ChemicalAnalysisMapper::toTestForAnalysisDTO(
        const shared_ptr<RegisteredTest> &test) {
    if (!test) {
        throw invalid_argument("RegisteredTest cannot be null when converting to TestForAnalysisDTO.");
    }

    list<TestParameterDTO> paramDTOs;
    const shared_ptr<ChemicalAnalysis> analysis = test->getChemicalAnalysis();

    for (const shared_ptr<Parameter> &param : test->getPrescribedParameters()) {
        if (!param) {
            continue;
        }

        bool alreadyRecorded = false;
        wstring recordedValue;
        wstring recordedAt;
        wstring rangeStatus = L"N/A";

        if (analysis) {
            const optional<shared_ptr<ParameterResult>> existing =
                    analysis->getResultForParameter(param->getID());
            if (existing.has_value() && existing.value()) {
                alreadyRecorded = true;
                recordedValue = existing.value()->getValue();
                recordedAt = existing.value()->getRecordedAt();
                rangeStatus = existing.value()->getReferenceRangeStatusText();
            }
        }

        paramDTOs.emplace_back(
                param->getID(),
                param->getName(),
                param->getMetric(),
                param->getMetricType() == MetricType::Numeric,
                param->getMinimumReferenceValue(),
                param->getMaximumReferenceValue(),
                alreadyRecorded,
                recordedValue,
                recordedAt,
                rangeStatus
        );
    }

    return TestForAnalysisDTO(
            test->getTestId(),
            test->getClient()->getName(),
            test->getTestType()->getInternalCode(),
            test->getSampleCollectionDate(),
            paramDTOs,
            test->isChemicalAnalysisComplete(),
            test->isReportFinalized()
    );
}

shared_ptr<ParameterResult> ChemicalAnalysisMapper::toParameterResult(
        const ParameterResultDTO &dto,
        const shared_ptr<Parameter> &parameter) {
    return make_shared<ParameterResult>(parameter, dto.value, dto.recordedAt);
}
