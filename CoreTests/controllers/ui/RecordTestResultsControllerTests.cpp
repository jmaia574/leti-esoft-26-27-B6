#include <list>
#include <memory>
#include <optional>
#include <stdexcept>
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "application/App.h"
#include "application/Bootstrap.h"
#include "controllers/ui/RecordTestResultsController.h"
#include "domain/dto/ParameterResultDTO.h"
#include "domain/dto/TestForAnalysisDTO.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/TestTypeParameter.h"
#include "domain/parameter/Parameter.h"
#include "domain/parameter/ParameterRepository.h"
#include "domain/services/ChemicalAnalysisService.h"
#include "domain/services/RegisteredTestService.h"
#include "domain/testType/TestType.h"
#include "infrastructure/barcode/SimulatedBarcodeGenerator.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"
#include "../../domain/services/ChemicalAnalysisServiceMock.h"

using ::testing::_;
using ::testing::Return;

class RecordTestResultsControllerFixture : public ::testing::Test {
protected:
    shared_ptr<MemoryRepositoryFactory> factory;
    shared_ptr<RegisteredTestRepository> testRepo;
    shared_ptr<ChemicalAnalysisService> analysisService;

    void SetUp() override {
        factory = make_shared<MemoryRepositoryFactory>();
        testRepo = factory->getRegisteredTestRepository();
        analysisService = make_shared<ChemicalAnalysisService>(testRepo);

        ParameterRepository params;
        ClientService clients(factory->getClientRepository());
        ClinicalAnalysisLaboratoryService labs(factory->getClinicalAnalysisLaboratoryRepository());
        TestTypeService testTypes(factory->getTestTypeRepository());
        RegisteredTestService registeredTests(
            factory->getClientRepository(),
            factory->getClinicalAnalysisLaboratoryRepository(),
            factory->getTestTypeRepository(),
            testRepo,
            make_shared<SimulatedBarcodeGenerator>()
        );

        Bootstrap::load(params, clients, labs, testTypes);
        Bootstrap::loadSampledTestsForUS50(registeredTests);
    }
};

TEST_F(RecordTestResultsControllerFixture, RejectsNullServiceAndDelegatesToMockedService) {
    EXPECT_THROW(RecordTestResultsController(nullptr), invalid_argument);

    auto mockService = make_shared<ChemicalAnalysisServiceMock>();
    RecordTestResultsController ctrl(mockService);

    TestForAnalysisDTO expectedDto(L"RT-MOCK", L"Alice", L"0001", L"2026-12-17", {}, false);
    EXPECT_CALL(*mockService, getTestBySampleBarcode(wstring(L"SMP-MOCK")))
        .Times(1)
        .WillOnce(Return(make_optional(expectedDto)));
    EXPECT_CALL(*mockService, recordTestResults(wstring(L"SMP-MOCK"), _))
        .Times(1)
        .WillOnce(Return(Result::OK()));

    ASSERT_TRUE(ctrl.getTestBySampleBarcode(L"SMP-MOCK").has_value());
    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-MOCK", {ParameterResultDTO(L"RBC01", L"4.8", L"2026-12-17 09:30")}).isOK());
}

TEST_F(RecordTestResultsControllerFixture, RecordsMultiSampleNumericAndQualitativeTestsEndToEnd) {
    RecordTestResultsController ctrl(analysisService);

    // Blood test: lookup via sample 1, record via sample 2 (AC50-1 & AC50-2)
    auto bloodLookup = ctrl.getTestBySampleBarcode(L"SMP-BLOOD-001");
    ASSERT_TRUE(bloodLookup.has_value());
    EXPECT_EQ(bloodLookup.value().parameters.size(), 3u);

    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-BLOOD-002", {
        ParameterResultDTO(L"RBC01", L"4.8", L"2026-12-17 10:00"),
        ParameterResultDTO(L"WBC01", L"12.5", L"2026-12-17 10:05"),
        ParameterResultDTO(L"PLT01", L"140", L"2026-12-17 10:10")
    }).isOK());

    auto updatedBlood = ctrl.getTestBySampleBarcode(L"SMP-BLOOD-001");
    ASSERT_TRUE(updatedBlood.has_value());
    EXPECT_TRUE(updatedBlood.value().analysisComplete);
    EXPECT_EQ(updatedBlood.value().parameters.front().referenceRangeStatus, L"Within Reference Range");
    EXPECT_EQ(updatedBlood.value().parameters.back().referenceRangeStatus, L"Below Reference Range");

    // Qualitative COVID-19 test
    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-COVID-001", {
        ParameterResultDTO(L"COV01", L"Negative", L"2026-12-17 11:30")
    }).isOK());
    auto updatedCovid = ctrl.getTestBySampleBarcode(L"SMP-COVID-001");
    ASSERT_TRUE(updatedCovid.has_value());
    EXPECT_TRUE(updatedCovid.value().analysisComplete);
    EXPECT_EQ(updatedCovid.value().parameters.front().referenceRangeStatus, L"N/A");
}

TEST_F(RecordTestResultsControllerFixture, RejectsInvalidInputsAndPreservesStoredState) {
    RecordTestResultsController ctrl(analysisService);

    EXPECT_FALSE(ctrl.getTestBySampleBarcode(L"SMP-404").has_value());
    EXPECT_THROW(ctrl.recordTestResults(L"SMP-BLOOD-001", {
        ParameterResultDTO(L"RBC01", L"invalid", L"2026-12-17 10:00")
    }), invalid_argument);
    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-BLOOD-001", {
        ParameterResultDTO(L"UNKNOWN", L"4.8", L"2026-12-17 10:00")
    }).isNOK());

    auto unchanged = ctrl.getTestBySampleBarcode(L"SMP-BLOOD-001");
    ASSERT_TRUE(unchanged.has_value());
    EXPECT_FALSE(unchanged.value().analysisComplete);
}

TEST_F(RecordTestResultsControllerFixture, ResolvesServiceViaAppSingletonByDefault) {
    auto &app = App::getInstance();
    auto client = make_shared<Client>(
        L"Carol Evans", L"55667788", L"5566778899", L"1991-07-20",
        L"Female", L"556677889", L"447955667788", L"carol@uklabs.co.uk"
    );
    auto lab = make_shared<ClinicalAnalysisLaboratory>(
        L"LAB50", L"Bristol Clinic", L"01179460050", L"bristol@uklabs.co.uk", L"08:00", L"18:00"
    );
    auto rbcAssoc = make_shared<TestTypeParameter>(make_shared<Parameter>(
        L"RBC01", L"Red Blood Cells", L"Erythrocyte count", L"10^12/L",
        MetricType::Numeric, 4.2, 5.4
    ));
    auto bloodType = make_shared<TestType>(L"5001", L"NH501", L"Blood collection", list<shared_ptr<TestTypeParameter>>{rbcAssoc});
    auto appTest = make_shared<RegisteredTest>(
        L"RT-APP-50", client, lab, bloodType,
        list<shared_ptr<TestTypeParameter>>{rbcAssoc}, L"2026-12-16", L"2026-12-17"
    );
    ASSERT_TRUE(appTest->recordSamples({L"SMP-APP-50A", L"SMP-APP-50B"}, L"MLT01").isOK());
    ASSERT_TRUE(app.getRegisteredTestService()->save(appTest).isOK());

    RecordTestResultsController ctrl;
    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-APP-50B", {
        ParameterResultDTO(L"RBC01", L"4.7", L"2026-12-17 14:00")
    }).isOK());

    auto after = ctrl.getTestBySampleBarcode(L"SMP-APP-50A");
    ASSERT_TRUE(after.has_value());
    EXPECT_TRUE(after.value().analysisComplete);
}
