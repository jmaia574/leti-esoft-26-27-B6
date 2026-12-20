#include "domain/services/ChemicalAnalysisService.h"

#include <stdexcept>
#include <utility>
#include "domain/mappers/ChemicalAnalysisMapper.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/shared/StringUtils.h"

ChemicalAnalysisService::ChemicalAnalysisService(shared_ptr<RegisteredTestRepository> repo)
    : repo(std::move(repo)) {
    if (!this->repo) {
        throw invalid_argument("RegisteredTestRepository cannot be null.");
    }
}

optional<TestForAnalysisDTO>
ChemicalAnalysisService::getTestBySampleBarcode(const wstring &sampleBarcode) {
    const wstring trimmedBarcode = StringUtils::trim(sampleBarcode);
    if (trimmedBarcode.empty()) {
        return nullopt;
    }

    const optional<shared_ptr<RegisteredTest>> found =
            this->repo->getBySampleBarcode(trimmedBarcode);
    if (!found.has_value() || !found.value()) {
        return nullopt;
    }

    return ChemicalAnalysisMapper::toTestForAnalysisDTO(found.value());
}

Result ChemicalAnalysisService::recordTestResults(const wstring &sampleBarcode,
                                                  const list<ParameterResultDTO> &results) {
    const wstring trimmedBarcode = StringUtils::trim(sampleBarcode);
    if (trimmedBarcode.empty()) {
        return Result::NOK(L"Sample barcode cannot be empty.");
    }
    if (results.empty()) {
        return Result::NOK(L"At least one parameter result must be provided.");
    }

    const optional<shared_ptr<RegisteredTest>> found =
            this->repo->getBySampleBarcode(trimmedBarcode);
    if (!found.has_value() || !found.value()) {
        return Result::NOK(L"No registered test found for sample barcode: " + trimmedBarcode);
    }

    shared_ptr<RegisteredTest> test = found.value();
    list<ParameterResult> domainResults;
    list<wstring> addedParameterCodes;

    for (const ParameterResultDTO &dto : results) {
        const wstring trimmedParamId = StringUtils::trim(dto.parameterId);
        const optional<shared_ptr<Parameter>> prescribed =
                test->getPrescribedParameter(trimmedParamId);
        if (!prescribed.has_value() || !prescribed.value()) {
            return Result::NOK(
                L"Parameter is not prescribed for this test: " + trimmedParamId
            );
        }

        // ChemicalAnalysisMapper instantiates ParameterResult, which validates
        // MetricType value constraints and timestamp invariants inside the domain entity.
        ParameterResult paramResult =
                ChemicalAnalysisMapper::toParameterResult(dto, prescribed.value());
        addedParameterCodes.push_back(paramResult.getParameterCode());
        domainResults.push_back(std::move(paramResult));
    }

    Result recordResult = test->recordParameterResults(domainResults);
    if (recordResult.isNOK()) {
        return recordResult;
    }

    try {
        Result saveResult = this->repo->save(test);
        if (saveResult.isNOK()) {
            test->rollbackRecordedResults(addedParameterCodes);
            return saveResult;
        }
        return Result::OK();
    } catch (...) {
        test->rollbackRecordedResults(addedParameterCodes);
        throw;
    }
}
