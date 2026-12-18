#ifndef LETI_ESOFT_26_27_B6_CHEMICALANALYSISMAPPER_H
#define LETI_ESOFT_26_27_B6_CHEMICALANALYSISMAPPER_H

#include <memory>
#include "domain/dto/ParameterResultDTO.h"
#include "domain/dto/TestForAnalysisDTO.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/parameter/Parameter.h"

using namespace std;

class ChemicalAnalysisMapper {
public:
    static TestForAnalysisDTO toTestForAnalysisDTO(const shared_ptr<RegisteredTest> &test);

    static shared_ptr<ParameterResult> toParameterResult(const ParameterResultDTO &dto,
                                                         const shared_ptr<Parameter> &parameter);
};

#endif // LETI_ESOFT_26_27_B6_CHEMICALANALYSISMAPPER_H
