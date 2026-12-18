#include <list>
#include <memory>
#include <optional>
#include <stdexcept>
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "application/App.h"
#include "controllers/ui/RecordTestResultsController.h"
#include "domain/dto/ParameterResultDTO.h"
#include "domain/dto/TestForAnalysisDTO.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Sample.h"
#include "domain/parameter/Parameter.h"
#include "domain/services/ChemicalAnalysisService.h"
#include "domain/testType/TestType.h"
#include "infrastructure/memory/MemoryRegisteredTestRepository.h"
#include "../../domain/services/ChemicalAnalysisServiceMock.h"

using ::testing::_;
using ::testing::Return;

class RecordTestResultsControllerFixture : public ::testing::Test {
protected:
    shared_ptr<MemoryRegisteredTestRepository> repo;
    shared_ptr<ChemicalAnalysisService> service;
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> lab;
    shared_ptr<TestType> bloodType;
    shared_ptr<TestType> covidType;
    shared_ptr<Parameter> rbcParam;
    shared_ptr<Parameter> wbcParam;
    shared_ptr<Parameter> covidParam;

    void SetUp() override {
        repo = make_shared<MemoryRegisteredTestRepository>();
        service = make_shared<ChemicalAnalysisService>(repo);

        client = make_shared<Client>(
            L"Alice Johnson", L"12345678", L"1234567890", L"1995-06-15",
            L"Female", L"987654321", L"447911123456", L"alice@uklabs.co.uk"
        );
        lab = make_shared<ClinicalAnalysisLaboratory>(
            L"LAB01", L"123 Oxford Street", L"02079460123",
            L"london@uklabs.co.uk", L"08:00", L"18:00"
        );
        bloodType = make_shared<TestType>(L"1001", L"NHS01", L"Venous blood draw");
        covidType = make_shared<TestType>(L"2001", L"NHS02", L"Nasopharyngeal swab");
        rbcParam = make_shared<Parameter>(
            L"RBC01", L"Red Blood Cells", L"Erythrocyte count", L"10^12/L",
            MetricType::Numeric, 4.2, 5.4
        );
        wbcParam = make_shared<Parameter>(
            L"WBC01", L"White Blood Cells", L"Leukocyte count", L"10^9/L",
            MetricType::Numeric, 4.0, 11.0
        );
        covidParam = make_shared<Parameter>(
            L"COV19", L"COVID-19", L"SARS-CoV-2 assay", L"Qualitative",
            MetricType::Qualitative
        );
    }

    shared_ptr<RegisteredTest> seedBloodTest(const wstring &id,
                                             const wstring &barcode1,
                                             const wstring &barcode2) {
        auto test = make_shared<RegisteredTest>(
            id, client, lab, bloodType,
            list<shared_ptr<Parameter>>{rbcParam, wbcParam},
            L"2026-11-10", L"2026-11-12"
        );
        test->addSample(make_shared<Sample>(barcode1));
        test->addSample(make_shared<Sample>(barcode2));
        return test;
    }
};

TEST_F(RecordTestResultsControllerFixture, RejectsNullServiceAndDelegatesToMockedService) {
    EXPECT_THROW(RecordTestResultsController(nullptr), invalid_argument);

    auto mockService = make_shared<ChemicalAnalysisServiceMock>();
    RecordTestResultsController ctrl(mockService);

    TestForAnalysisDTO expectedDto(L"TST-MOCK", L"Alice", L"1001", L"2026-11-12", {}, false);
    EXPECT_CALL(*mockService, getTestBySampleBarcode(wstring(L"SMP-MOCK")))
        .Times(1)
        .WillOnce(Return(make_optional(expectedDto)));
    EXPECT_CALL(*mockService, recordTestResults(wstring(L"SMP-MOCK"), _))
        .Times(1)
        .WillOnce(Return(Result::OK()));

    ASSERT_TRUE(ctrl.getTestBySampleBarcode(L"SMP-MOCK").has_value());
    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-MOCK", {ParameterResultDTO(L"RBC01", L"4.8", L"2026-11-12 09:30")}).isOK());
}

TEST_F(RecordTestResultsControllerFixture, RecordsMultiSampleNumericAndQualitativeTestsEndToEnd) {
    auto bloodTest = seedBloodTest(L"TST-BLD-1", L"SMP-B1", L"SMP-B2");
    auto covidTest = make_shared<RegisteredTest>(
        L"TST-COV-1", client, lab, covidType,
        list<shared_ptr<Parameter>>{covidParam}, L"2026-11-10", L"2026-11-12"
    );
    covidTest->addSample(make_shared<Sample>(L"SMP-C1"));
    ASSERT_TRUE(repo->save(bloodTest).isOK());
    ASSERT_TRUE(repo->save(covidTest).isOK());

    RecordTestResultsController ctrl(service);

    // Lookup via sample 1, record via sample 2 (AC50-1 & AC50-2)
    ASSERT_TRUE(ctrl.getTestBySampleBarcode(L"SMP-B1").has_value());
    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-B2", {
        ParameterResultDTO(L"RBC01", L"4.8", L"2026-11-12 10:00"),
        ParameterResultDTO(L"WBC01", L"12.5", L"2026-11-12 10:05")
    }).isOK());

    auto updatedBlood = ctrl.getTestBySampleBarcode(L"SMP-B1");
    ASSERT_TRUE(updatedBlood.has_value());
    EXPECT_TRUE(updatedBlood.value().analysisComplete);
    EXPECT_EQ(updatedBlood.value().parameters.front().referenceRangeStatus, L"Within Reference Range");
    EXPECT_EQ(updatedBlood.value().parameters.back().referenceRangeStatus, L"Above Reference Range");

    // Single-parameter qualitative COVID-19 test
    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-C1", {
        ParameterResultDTO(L"COV19", L"Negative", L"2026-11-12 11:30")
    }).isOK());
    auto updatedCovid = ctrl.getTestBySampleBarcode(L"SMP-C1");
    ASSERT_TRUE(updatedCovid.has_value());
    EXPECT_TRUE(updatedCovid.value().analysisComplete);
    EXPECT_EQ(updatedCovid.value().parameters.front().referenceRangeStatus, L"N/A");
}

TEST_F(RecordTestResultsControllerFixture, RejectsInvalidInputsAndPreservesStoredState) {
    auto bloodTest = seedBloodTest(L"TST-BLD-2", L"SMP-B3", L"SMP-B4");
    ASSERT_TRUE(repo->save(bloodTest).isOK());

    RecordTestResultsController ctrl(service);
    EXPECT_FALSE(ctrl.getTestBySampleBarcode(L"SMP-404").has_value());
    EXPECT_THROW(ctrl.recordTestResults(L"SMP-B3", {ParameterResultDTO(L"RBC01", L"invalid", L"2026-11-12 10:00")}), invalid_argument);
    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-B3", {ParameterResultDTO(L"UNKNOWN", L"4.8", L"2026-11-12 10:00")}).isNOK());
    EXPECT_FALSE(bloodTest->hasChemicalAnalysis());
}

TEST_F(RecordTestResultsControllerFixture, ResolvesServiceViaAppSingletonByDefault) {
    auto appService = App::getInstance().getChemicalAnalysisService();
    auto appTest = seedBloodTest(L"TST-APP-50", L"SMP-APP-50A", L"SMP-APP-50B");
    ASSERT_TRUE(appService->registerTest(appTest).isOK());

    RecordTestResultsController ctrl;
    EXPECT_TRUE(ctrl.recordTestResults(L"SMP-APP-50B", {
        ParameterResultDTO(L"RBC01", L"4.5", L"2026-11-12 14:00"),
        ParameterResultDTO(L"WBC01", L"6.0", L"2026-11-12 14:05")
    }).isOK());

    auto after = ctrl.getTestBySampleBarcode(L"SMP-APP-50A");
    ASSERT_TRUE(after.has_value());
    EXPECT_TRUE(after.value().analysisComplete);
}
