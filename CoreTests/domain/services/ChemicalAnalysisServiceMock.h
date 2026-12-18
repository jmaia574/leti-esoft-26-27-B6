#ifndef LETI_ESOFT_26_27_B6_CHEMICALANALYSISSERVICEMOCK_H
#define LETI_ESOFT_26_27_B6_CHEMICALANALYSISSERVICEMOCK_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "gmock/gmock.h"
#include "domain/services/ChemicalAnalysisService.h"
#include "../repositories/RegisteredTestRepositoryMock.h"

class ChemicalAnalysisServiceMock : public ChemicalAnalysisService {
public:
    ChemicalAnalysisServiceMock()
        : ChemicalAnalysisService(make_shared<::testing::NiceMock<RegisteredTestRepositoryMock>>()) {}

    MOCK_METHOD(optional<TestForAnalysisDTO>, getTestBySampleBarcode, (const wstring &sampleBarcode), (override));
    MOCK_METHOD(Result, recordTestResults, (const wstring &sampleBarcode, const list<ParameterResultDTO> &results), (override));
    MOCK_METHOD(Result, registerTest, (shared_ptr<RegisteredTest> test), (override));
    MOCK_METHOD(list<shared_ptr<RegisteredTest>>, getAllTests, (), (override));
};

#endif // LETI_ESOFT_26_27_B6_CHEMICALANALYSISSERVICEMOCK_H
