#include <list>
#include <memory>
#include <optional>
#include <stdexcept>
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "domain/dto/ParameterResultDTO.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Sample.h"
#include "domain/parameter/Parameter.h"
#include "domain/services/ChemicalAnalysisService.h"
#include "domain/testType/TestType.h"
#include "../repositories/RegisteredTestRepositoryMock.h"

using ::testing::_;
using ::testing::Return;

class ChemicalAnalysisServiceFixture : public ::testing::Test {
protected:
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> lab;
    shared_ptr<TestType> bloodType;
    shared_ptr<TestType> covidType;
    shared_ptr<Parameter> rbcParam;
    shared_ptr<Parameter> wbcParam;
    shared_ptr<Parameter> covidParam;

    void SetUp() override {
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

    shared_ptr<RegisteredTest> createBloodTest() {
        auto test = make_shared<RegisteredTest>(
            L"TST-BLOOD", client, lab, bloodType,
            list<shared_ptr<Parameter>>{rbcParam, wbcParam},
            L"2026-11-10", L"2026-11-12"
        );
        test->addSample(make_shared<Sample>(L"SMP-001"));
        test->addSample(make_shared<Sample>(L"SMP-002"));
        return test;
    }

    shared_ptr<RegisteredTest> createCovidTest() {
        auto test = make_shared<RegisteredTest>(
            L"TST-COVID", client, lab, covidType,
            list<shared_ptr<Parameter>>{covidParam},
            L"2026-11-10", L"2026-11-12"
        );
        test->addSample(make_shared<Sample>(L"SMP-COV-1"));
        return test;
    }
};

TEST_F(ChemicalAnalysisServiceFixture, RejectsNullRepositoryAndEmptyOrUnknownBarcodes) {
    EXPECT_THROW(ChemicalAnalysisService(nullptr), invalid_argument);

    auto repo = make_shared<RegisteredTestRepositoryMock>();
    ChemicalAnalysisService service(repo);

    EXPECT_CALL(*repo, getBySampleBarcode(wstring(L"SMP-404"))).Times(2).WillRepeatedly(Return(nullopt));
    EXPECT_CALL(*repo, save(_)).Times(0);

    EXPECT_FALSE(service.getTestBySampleBarcode(L"   ").has_value());
    EXPECT_FALSE(service.getTestBySampleBarcode(L"SMP-404").has_value());
    EXPECT_TRUE(service.recordTestResults(L"", {ParameterResultDTO(L"RBC01", L"4.8", L"2026-11-12 09:30")}).isNOK());
    EXPECT_TRUE(service.recordTestResults(L"SMP-001", {}).isNOK());
    EXPECT_TRUE(service.recordTestResults(L"SMP-404", {ParameterResultDTO(L"RBC01", L"4.8", L"2026-11-12 09:30")}).isNOK());
}

TEST_F(ChemicalAnalysisServiceFixture, LooksUpTestBySampleBarcodeAndMapsToDTO) {
    auto repo = make_shared<RegisteredTestRepositoryMock>();
    ChemicalAnalysisService service(repo);
    auto test = createBloodTest();

    EXPECT_CALL(*repo, getBySampleBarcode(wstring(L"SMP-001")))
        .Times(1)
        .WillOnce(Return(make_optional(test)));

    auto dto = service.getTestBySampleBarcode(L"  SMP-001 ");
    ASSERT_TRUE(dto.has_value());
    EXPECT_EQ(dto.value().testId, L"TST-BLOOD");
    EXPECT_EQ(dto.value().parameters.size(), 2u);
}

TEST_F(ChemicalAnalysisServiceFixture, RecordsIncrementalNumericAndQualitativeResultsUntilComplete) {
    auto repo = make_shared<RegisteredTestRepositoryMock>();
    ChemicalAnalysisService service(repo);
    auto bloodTest = createBloodTest();
    auto covidTest = createCovidTest();

    EXPECT_CALL(*repo, getBySampleBarcode(wstring(L"SMP-001"))).WillOnce(Return(make_optional(bloodTest)));
    EXPECT_CALL(*repo, getBySampleBarcode(wstring(L"SMP-002"))).WillOnce(Return(make_optional(bloodTest)));
    EXPECT_CALL(*repo, save(bloodTest)).Times(2).WillRepeatedly(Return(Result::OK()));

    EXPECT_TRUE(service.recordTestResults(L"SMP-001", {ParameterResultDTO(L"RBC01", L"4.8", L"2026-11-12 09:30")}).isOK());
    EXPECT_FALSE(bloodTest->isChemicalAnalysisComplete());
    EXPECT_TRUE(service.recordTestResults(L"SMP-002", {ParameterResultDTO(L"WBC01", L"7.1", L"2026-11-12 09:35")}).isOK());
    EXPECT_TRUE(bloodTest->isChemicalAnalysisComplete());

    EXPECT_CALL(*repo, getBySampleBarcode(wstring(L"SMP-COV-1"))).WillOnce(Return(make_optional(covidTest)));
    EXPECT_CALL(*repo, save(covidTest)).Times(1).WillOnce(Return(Result::OK()));

    EXPECT_TRUE(service.recordTestResults(L"SMP-COV-1", {ParameterResultDTO(L"COV19", L"Positive", L"2026-11-12 10:00")}).isOK());
    EXPECT_TRUE(covidTest->isChemicalAnalysisComplete());
}

TEST_F(ChemicalAnalysisServiceFixture, RejectsDomainViolationsWithoutSaving) {
    auto repo = make_shared<RegisteredTestRepositoryMock>();
    ChemicalAnalysisService service(repo);
    auto bloodTest = createBloodTest();

    EXPECT_CALL(*repo, getBySampleBarcode(wstring(L"SMP-001"))).WillRepeatedly(Return(make_optional(bloodTest)));
    EXPECT_CALL(*repo, save(_)).Times(0);

    // Non-prescribed parameter, invalid numeric value, and timestamp before collection date
    EXPECT_TRUE(service.recordTestResults(L"SMP-001", {ParameterResultDTO(L"COV19", L"Negative", L"2026-11-12 09:30")}).isNOK());
    EXPECT_THROW(service.recordTestResults(L"SMP-001", {ParameterResultDTO(L"RBC01", L"not-a-number", L"2026-11-12 09:30")}), invalid_argument);
    EXPECT_TRUE(service.recordTestResults(L"SMP-001", {ParameterResultDTO(L"RBC01", L"4.8", L"2026-11-11 09:30")}).isNOK());
    EXPECT_FALSE(bloodTest->hasChemicalAnalysis());
}

TEST_F(ChemicalAnalysisServiceFixture, RollsBackRecordedResultsOnRepositorySaveFailure) {
    auto repo = make_shared<RegisteredTestRepositoryMock>();
    ChemicalAnalysisService service(repo);
    auto bloodTest = createBloodTest();

    EXPECT_CALL(*repo, getBySampleBarcode(wstring(L"SMP-001"))).WillOnce(Return(make_optional(bloodTest)));
    EXPECT_CALL(*repo, save(bloodTest)).WillOnce(Return(Result::NOK(L"Database persistence error")));

    EXPECT_TRUE(service.recordTestResults(
        L"SMP-001", {ParameterResultDTO(L"RBC01", L"4.8", L"2026-11-12 09:30")}
    ).isNOK());
    EXPECT_FALSE(bloodTest->hasChemicalAnalysis());
}
