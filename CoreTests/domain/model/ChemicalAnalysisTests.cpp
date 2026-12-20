#include <list>
#include <memory>
#include <stdexcept>
#include <string>
#include "gtest/gtest.h"
#include "domain/dto/ParameterResultDTO.h"
#include "domain/dto/TestForAnalysisDTO.h"
#include "domain/mappers/ChemicalAnalysisMapper.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Report.h"
#include "domain/model/TestTypeParameter.h"
#include "domain/parameter/Parameter.h"
#include "domain/testType/TestType.h"

class ChemicalAnalysisDomainFixture : public ::testing::Test {
protected:
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> lab;
    shared_ptr<Parameter> rbcParam;
    shared_ptr<Parameter> wbcParam;
    shared_ptr<Parameter> covidParam;
    shared_ptr<TestTypeParameter> rbcAssoc;
    shared_ptr<TestTypeParameter> wbcAssoc;
    shared_ptr<TestTypeParameter> covidAssoc;
    shared_ptr<TestType> bloodType;

    void SetUp() override {
        client = make_shared<Client>(
            L"Alice Johnson", L"12345678", L"1234567890", L"1995-06-15",
            L"Female", L"987654321", L"447911123456", L"alice@uklabs.co.uk"
        );
        lab = make_shared<ClinicalAnalysisLaboratory>(
            L"LAB01", L"123 Oxford Street", L"02079460123",
            L"london@uklabs.co.uk", L"08:00", L"18:00"
        );
        rbcParam = make_shared<Parameter>(
            L"RBC01", L"Red Blood Cells", L"Erythrocyte count", L"10^12/L",
            MetricType::Numeric, 4.2, 5.4
        );
        wbcParam = make_shared<Parameter>(
            L"WBC01", L"White Blood Cells", L"Leukocyte count", L"10^9/L",
            MetricType::Numeric, 4.0, 11.0
        );
        covidParam = make_shared<Parameter>(
            L"COV01", L"SARS-CoV-2", L"Virus detection", L"Positive/Negative",
            MetricType::Qualitative
        );
        rbcAssoc = make_shared<TestTypeParameter>(rbcParam);
        wbcAssoc = make_shared<TestTypeParameter>(wbcParam);
        covidAssoc = make_shared<TestTypeParameter>(covidParam);
        bloodType = make_shared<TestType>(
            L"0001", L"NH001", L"Blood collection",
            list<shared_ptr<TestTypeParameter>>{rbcAssoc, wbcAssoc}
        );
    }

    shared_ptr<RegisteredTest> createSampledBloodTest(const wstring &id = L"RT-501") {
        auto test = make_shared<RegisteredTest>(
            id, client, lab, bloodType,
            list<shared_ptr<TestTypeParameter>>{rbcAssoc, wbcAssoc},
            L"2026-11-10", L"2026-11-12"
        );
        test->recordSamples({L"SMP-001", L"SMP-002"}, L"MLT01");
        return test;
    }
};

TEST_F(ChemicalAnalysisDomainFixture, ParameterResultValidatesNumericAndFramesReferenceRange) {
    ParameterResult low(rbcParam, L"3.9", L"2026-11-12 09:30");
    ParameterResult normal(rbcParam, L" 4.8 ", L"2026-11-12 09:30");
    ParameterResult high(rbcParam, L"5.9", L"2026-11-12 09:30");

    EXPECT_EQ(low.getReferenceRangeStatus(), ReferenceRangeStatus::BelowReferenceRange);
    EXPECT_EQ(normal.getReferenceRangeStatus(), ReferenceRangeStatus::WithinReferenceRange);
    EXPECT_EQ(high.getReferenceRangeStatus(), ReferenceRangeStatus::AboveReferenceRange);
    EXPECT_EQ(high.getReferenceRangeStatusText(), L"Above Reference Range");
    EXPECT_EQ(normal.getReferenceRange(), L"4.2 - 5.4");
    EXPECT_NE(normal.toFormattedString().find(L"(Ref: 4.2 - 5.4)"), wstring::npos);

    EXPECT_THROW(ParameterResult(nullptr, L"4.8", L"2026-11-12 09:30"), invalid_argument);
    EXPECT_THROW(ParameterResult(rbcParam, L"Positive", L"2026-11-12 09:30"), invalid_argument);
    EXPECT_THROW(ParameterResult(rbcParam, L"NaN", L"2026-11-12 09:30"), invalid_argument);
}

TEST_F(ChemicalAnalysisDomainFixture, ParameterResultValidatesQualitativeWithNotApplicableRange) {
    ParameterResult result(covidParam, L"  Negative  ", L"2026-11-12 14:15");
    EXPECT_EQ(result.getParameterCode(), L"COV01");
    EXPECT_EQ(result.getValue(), L"Negative");
    EXPECT_EQ(result.getReferenceRange(), L"");
    EXPECT_EQ(result.getReferenceRangeStatus(), ReferenceRangeStatus::NotApplicable);
    EXPECT_EQ(result.getReferenceRangeStatusText(), L"N/A");

    EXPECT_THROW(ParameterResult(covidParam, L"   ", L"2026-11-12 14:15"), invalid_argument);
    EXPECT_THROW(ParameterResult(covidParam, wstring(101, L'X'), L"2026-11-12 14:15"), invalid_argument);
}

TEST_F(ChemicalAnalysisDomainFixture, ParameterResultValidatesTimestampCalendarLeapYearAndFuture) {
    EXPECT_TRUE(ParameterResult::isValidTimestamp(L"2024-02-29 23:59"));
    EXPECT_FALSE(ParameterResult::isValidTimestamp(L"2023-02-29 10:00"));
    EXPECT_FALSE(ParameterResult::isValidTimestamp(L"2026-11-12 24:00"));
    EXPECT_FALSE(ParameterResult::isValidTimestamp(L"2026-11-12"));
    EXPECT_FALSE(ParameterResult::isValidTimestamp(L"2999-01-01 10:00"));
    EXPECT_THROW(ParameterResult(rbcParam, L"4.8", L"2999-01-01 10:00"), invalid_argument);
}

TEST_F(ChemicalAnalysisDomainFixture, RegisteredTestEnforcesPreconditionsAndMultiSampleMatching) {
    // Test without samples rejects recording
    RegisteredTest unsampled(
        L"RT-NS", client, lab, bloodType,
        list<shared_ptr<TestTypeParameter>>{rbcAssoc}, L"2026-11-10", L"2026-11-12"
    );
    ParameterResult validRbc(rbcParam, L"4.8", L"2026-11-12 09:30");
    EXPECT_TRUE(unsampled.recordParameterResults({validRbc}).isNOK());

    // Multi-sample matching & atomic validation rules
    auto test = createSampledBloodTest();
    EXPECT_TRUE(test->hasSampleBarcode(L"SMP-001"));
    EXPECT_TRUE(test->hasSampleBarcode(L"  SMP-002 "));
    EXPECT_FALSE(test->hasSampleBarcode(L"SMP-999"));

    ParameterResult unprescribed(covidParam, L"Negative", L"2026-11-12 09:30");
    ParameterResult tooEarly(wbcParam, L"7.2", L"2026-11-11 23:59");
    ParameterResult dupRbc(rbcParam, L"5.0", L"2026-11-12 09:35");

    EXPECT_TRUE(test->recordParameterResults({unprescribed}).isNOK());
    EXPECT_TRUE(test->recordParameterResults({validRbc, tooEarly}).isNOK());
    EXPECT_TRUE(test->recordParameterResults({validRbc, dupRbc}).isNOK());
    EXPECT_TRUE(test->getParameterResults().empty());
}

TEST_F(ChemicalAnalysisDomainFixture, RegisteredTestCompletesOnlyWhenAllParametersRecordedAndLocksAfterReport) {
    auto test = createSampledBloodTest();
    ParameterResult validRbc(rbcParam, L"4.8", L"2026-11-12 09:30");
    ParameterResult validWbc(wbcParam, L"7.2", L"2026-11-12 10:00");

    // Partial results: NOT yet eligible for Specialist Doctor diagnosis (US60)
    EXPECT_TRUE(test->recordParameterResults({validRbc}).isOK());
    EXPECT_FALSE(test->isChemicalAnalysisComplete());
    EXPECT_FALSE(test->isPendingDiagnosis());
    EXPECT_TRUE(test->recordParameterResults({validRbc}).isNOK());

    // Completing all prescribed parameters makes test eligible for US60
    EXPECT_TRUE(test->recordParameterResults({validWbc}).isOK());
    EXPECT_TRUE(test->isChemicalAnalysisComplete());
    EXPECT_TRUE(test->isPendingDiagnosis());

    // Once US60 assigns a report, further US50 edits are locked
    ASSERT_TRUE(test->assignReport(make_shared<Report>(
        L"Normal panel", L"All parameters normal.", L"2026-11-12 12:00"
    )).isOK());
    EXPECT_TRUE(test->recordParameterResults({validRbc}).isNOK());
}

TEST_F(ChemicalAnalysisDomainFixture, MapperConvertsRegisteredTestAndParameterResultDTO) {
    auto test = createSampledBloodTest();
    ParameterResult model = ChemicalAnalysisMapper::toParameterResult(
        ParameterResultDTO(L"RBC01", L"5.8", L"2026-11-12 11:00"), rbcParam
    );
    ASSERT_TRUE(test->recordParameterResults({model}).isOK());

    TestForAnalysisDTO dto = ChemicalAnalysisMapper::toTestForAnalysisDTO(test);
    EXPECT_EQ(dto.testId, L"RT-501");
    EXPECT_EQ(dto.testTypeCode, L"0001");
    EXPECT_FALSE(dto.analysisComplete);
    EXPECT_EQ(dto.parameters.front().referenceRangeStatus, L"Above Reference Range");
    EXPECT_THROW(ChemicalAnalysisMapper::toTestForAnalysisDTO(nullptr), invalid_argument);
}
