#include <list>
#include <memory>
#include <stdexcept>
#include <string>
#include "gtest/gtest.h"
#include "domain/dto/ParameterResultDTO.h"
#include "domain/dto/TestForAnalysisDTO.h"
#include "domain/mappers/ChemicalAnalysisMapper.h"
#include "domain/model/ChemicalAnalysis.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Sample.h"
#include "domain/parameter/Parameter.h"
#include "domain/testType/TestType.h"

class ChemicalAnalysisDomainFixture : public ::testing::Test {
protected:
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> lab;
    shared_ptr<TestType> bloodType;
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

    shared_ptr<RegisteredTest> createBloodTestWithSamples(const wstring &id = L"TST-001") {
        auto test = make_shared<RegisteredTest>(
            id, client, lab, bloodType,
            list<shared_ptr<Parameter>>{rbcParam, wbcParam},
            L"2026-11-10", L"2026-11-12"
        );
        test->addSample(make_shared<Sample>(L"SMP-001"));
        test->addSample(make_shared<Sample>(L"SMP-002"));
        return test;
    }
};

TEST_F(ChemicalAnalysisDomainFixture, SampleValidatesCode128BarcodesAndMatching) {
    Sample sample(L"  SMP-ABC-123  ");
    EXPECT_EQ(sample.getBarcode(), L"SMP-ABC-123");
    EXPECT_TRUE(sample.hasBarcode(L"SMP-ABC-123"));
    EXPECT_FALSE(sample.hasBarcode(L"SMP-OTHER"));

    EXPECT_THROW(Sample(L""), invalid_argument);
    EXPECT_THROW(Sample(L"SMP 001"), invalid_argument);
    EXPECT_THROW(Sample(wstring(65, L'A')), invalid_argument);
}

TEST_F(ChemicalAnalysisDomainFixture, ParameterResultValidatesNumericValuesAndFramesReferenceRange) {
    ParameterResult low(rbcParam, L"3.9", L"2026-11-12 09:30");
    ParameterResult normal(rbcParam, L" 4.8 ", L"2026-11-12 09:30");
    ParameterResult high(rbcParam, L"5.9", L"2026-11-12 09:30");

    EXPECT_EQ(low.evaluateReferenceRange(), ReferenceRangeStatus::BelowReferenceRange);
    EXPECT_EQ(normal.evaluateReferenceRange(), ReferenceRangeStatus::WithinReferenceRange);
    EXPECT_EQ(high.evaluateReferenceRange(), ReferenceRangeStatus::AboveReferenceRange);
    EXPECT_EQ(high.getReferenceRangeStatusText(), L"Above Reference Range");

    EXPECT_THROW(ParameterResult(nullptr, L"4.8", L"2026-11-12 09:30"), invalid_argument);
    EXPECT_THROW(ParameterResult(rbcParam, L"Positive", L"2026-11-12 09:30"), invalid_argument);
    EXPECT_THROW(ParameterResult(rbcParam, L"NaN", L"2026-11-12 09:30"), invalid_argument);
}

TEST_F(ChemicalAnalysisDomainFixture, ParameterResultValidatesQualitativeValuesWithNotApplicableRange) {
    ParameterResult result(covidParam, L"  Negative  ", L"2026-11-12 14:15");
    EXPECT_EQ(result.getValue(), L"Negative");
    EXPECT_FALSE(result.getNumericValue().has_value());
    EXPECT_EQ(result.evaluateReferenceRange(), ReferenceRangeStatus::NotApplicable);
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

TEST_F(ChemicalAnalysisDomainFixture, ChemicalAnalysisPreventsDuplicatesAndTracksCompleteness) {
    ChemicalAnalysis analysis;
    auto r1 = make_shared<ParameterResult>(rbcParam, L"4.8", L"2026-11-12 09:30");
    auto r1Dup = make_shared<ParameterResult>(rbcParam, L"5.0", L"2026-11-12 10:00");
    auto r2 = make_shared<ParameterResult>(wbcParam, L"6.5", L"2026-11-12 09:35");

    // Atomic duplicate rejection within a batch
    EXPECT_TRUE(analysis.addParameterResults({r1, r1Dup}).isNOK());
    EXPECT_EQ(analysis.countResults(), 0u);

    // Partial -> duplicate rejected -> complete
    EXPECT_TRUE(analysis.addParameterResults({r1}).isOK());
    EXPECT_FALSE(analysis.isCompleteFor({rbcParam, wbcParam}));
    EXPECT_TRUE(analysis.addParameterResults({r1Dup}).isNOK());
    EXPECT_TRUE(analysis.addParameterResults({r2}).isOK());
    EXPECT_TRUE(analysis.isCompleteFor({rbcParam, wbcParam}));
}

TEST_F(ChemicalAnalysisDomainFixture, RegisteredTestEnforcesPreconditionsMultiSampleAndFinalizationLock) {
    // Constructor preconditions (dates & mandatory associations)
    EXPECT_THROW(RegisteredTest(L"TST-BAD", client, lab, bloodType, {}, L"2026-11-10", L"2026-11-12"), invalid_argument);
    EXPECT_THROW(RegisteredTest(L"TST-BAD", client, lab, bloodType, {rbcParam}, L"2026-11-15", L"2026-11-12"), invalid_argument);

    // Test without samples rejects recording
    RegisteredTest noSampleTest(L"TST-NS", client, lab, bloodType, {rbcParam}, L"2026-11-10", L"2026-11-12");
    auto validRbc = make_shared<ParameterResult>(rbcParam, L"4.8", L"2026-11-12 09:30");
    EXPECT_TRUE(noSampleTest.recordParameterResults({validRbc}).isNOK());

    // Multi-sample matching & validation rules (non-prescribed, before collection date, atomic failure)
    auto test = createBloodTestWithSamples();
    EXPECT_TRUE(test->hasSampleBarcode(L"SMP-001"));
    EXPECT_TRUE(test->hasSampleBarcode(L"SMP-002"));
    EXPECT_TRUE(test->addSample(make_shared<Sample>(L"SMP-001")).isNOK());

    auto unprescribed = make_shared<ParameterResult>(covidParam, L"Negative", L"2026-11-12 09:30");
    auto tooEarly = make_shared<ParameterResult>(wbcParam, L"7.2", L"2026-11-11 23:59");
    EXPECT_TRUE(test->recordParameterResults({unprescribed}).isNOK());
    EXPECT_TRUE(test->recordParameterResults({validRbc, tooEarly}).isNOK());
    EXPECT_FALSE(test->hasChemicalAnalysis());

    // Incremental completion & report finalization lock
    auto validWbc = make_shared<ParameterResult>(wbcParam, L"7.2", L"2026-11-12 10:00");
    EXPECT_TRUE(test->recordParameterResults({validRbc}).isOK());
    EXPECT_TRUE(test->markReportFinalized().isNOK());
    EXPECT_TRUE(test->recordParameterResults({validWbc}).isOK());
    EXPECT_TRUE(test->isChemicalAnalysisComplete());
    EXPECT_TRUE(test->markReportFinalized().isOK());
    EXPECT_TRUE(test->recordParameterResults({validRbc}).isNOK());
}

TEST_F(ChemicalAnalysisDomainFixture, MapperConvertsRegisteredTestAndParameterResultDTO) {
    auto test = createBloodTestWithSamples();
    shared_ptr<ParameterResult> model = ChemicalAnalysisMapper::toParameterResult(
        ParameterResultDTO(L"RBC01", L"5.8", L"2026-11-12 11:00"), rbcParam
    );
    ASSERT_TRUE(test->recordParameterResults({model}).isOK());

    TestForAnalysisDTO dto = ChemicalAnalysisMapper::toTestForAnalysisDTO(test);
    EXPECT_EQ(dto.testId, L"TST-001");
    EXPECT_EQ(dto.testTypeCode, L"1001");
    EXPECT_FALSE(dto.analysisComplete);
    EXPECT_EQ(dto.parameters.front().referenceRangeStatus, L"Above Reference Range");
    EXPECT_THROW(ChemicalAnalysisMapper::toTestForAnalysisDTO(nullptr), invalid_argument);
}
