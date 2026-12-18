#include <list>
#include <memory>
#include <stdexcept>
#include <string>
#include "gtest/gtest.h"
#include "domain/mappers/RegisteredTestMapper.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Report.h"

using namespace std;

namespace {

class RegisteredTestMapperFixture : public ::testing::Test {
protected:
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> laboratory;
    shared_ptr<TestTypeParameter> rbcParam;
    shared_ptr<TestTypeParameter> covParam;
    shared_ptr<TestType> mixedType;

    void SetUp() override {
        client = make_shared<Client>(
            L"John Doe", L"12345678", L"1234567890", L"1992-04-10",
            L"Male", L"987654321", L"447700900001", L"john@example.com"
        );
        laboratory = make_shared<ClinicalAnalysisLaboratory>(
            L"LAB01", L"London", L"02079460901", L"lab01@example.com", L"08:00", L"18:00"
        );
        rbcParam = make_shared<TestTypeParameter>(make_shared<Parameter>(
            L"RBC01", L"Red Blood Cells", L"Red blood cell count",
            L"10^12/L", MetricType::Numeric, 4.2, 5.9
        ));
        covParam = make_shared<TestTypeParameter>(make_shared<Parameter>(
            L"COV01", L"SARS-CoV-2", L"Virus detection",
            L"Positive/Negative", MetricType::Qualitative
        ));
        mixedType = make_shared<TestType>(
            L"0001", L"NH001", L"Blood and swab panel",
            list<shared_ptr<TestTypeParameter>>{rbcParam, covParam}
        );
    }
};

} // namespace

// AC31-2: Summary DTO mapping preserves order and exposes testId, testTypeCode, and sampleCollectionDate.
TEST_F(RegisteredTestMapperFixture, MapsCompletedTestsToSummaryDTOsPreservingOrder) {
    auto recent = make_shared<RegisteredTest>(
        L"RT-2", client, laboratory, mixedType,
        list<shared_ptr<TestTypeParameter>>{covParam}, L"2026-12-14", L"2026-12-15"
    );
    auto older = make_shared<RegisteredTest>(
        L"RT-1", client, laboratory, mixedType,
        list<shared_ptr<TestTypeParameter>>{rbcParam}, L"2026-12-09", L"2026-12-10"
    );

    const list<TestSummaryDTO> dtos = RegisteredTestMapper::toSummaryDTO({recent, older});

    ASSERT_EQ(dtos.size(), 2u);
    EXPECT_EQ(dtos.front().testId, L"RT-2");
    EXPECT_EQ(dtos.front().testTypeCode, L"0001");
    EXPECT_EQ(dtos.front().sampleCollectionDate, L"2026-12-15");
    EXPECT_EQ(dtos.back().testId, L"RT-1");
    EXPECT_EQ(dtos.back().sampleCollectionDate, L"2026-12-10");
}

// AC31-6: Empty domain list maps cleanly to empty summary DTO list.
TEST_F(RegisteredTestMapperFixture, MapsEmptyListToEmptySummaryDTOs) {
    const list<TestSummaryDTO> dtos = RegisteredTestMapper::toSummaryDTO({});
    EXPECT_TRUE(dtos.empty());
}

// AC31-1, AC31-5: Maps sampleCollectionDate, numeric parameter framed with Ref, qualitative parameter without Ref, and report.
TEST_F(RegisteredTestMapperFixture, MapsCompletedTestWithNumericAndQualitativeParametersToResultDTO) {
    auto test = make_shared<RegisteredTest>(
        L"RT-3", client, laboratory, mixedType,
        list<shared_ptr<TestTypeParameter>>{rbcParam, covParam}, L"2026-12-14", L"2026-12-15"
    );
    test->addParameterResult(ParameterResult(
        L"RBC01", L"Red Blood Cells", L"4.9", L"10^12/L", L"4.2 - 5.9", L"2026-12-15 10:00"
    ));
    test->addParameterResult(ParameterResult(
        L"COV01", L"SARS-CoV-2", L"Negative", L"Positive/Negative", L"", L"2026-12-15 10:05"
    ));
    ASSERT_TRUE(test->assignReport(make_shared<Report>(
        L"Healthy profile",
        L"Red blood cells within reference range and SARS-CoV-2 not detected.",
        L"2026-12-15 16:00"
    )).isOK());

    const TestResultDTO dto = RegisteredTestMapper::toResultDTO(test);

    EXPECT_EQ(dto.sampleCollectionDate, L"2026-12-15");
    EXPECT_EQ(dto.diagnosis, L"Healthy profile");
    EXPECT_EQ(dto.reportText, L"Red blood cells within reference range and SARS-CoV-2 not detected.");
    ASSERT_EQ(dto.parameterResults.size(), 2u);
    EXPECT_NE(dto.parameterResults.front().find(L"(Ref: 4.2 - 5.9)"), wstring::npos);
    EXPECT_EQ(dto.parameterResults.back().find(L"(Ref:"), wstring::npos);
    EXPECT_NE(dto.parameterResults.back().find(L"Negative"), wstring::npos);
}

// AC31-1, AC31-4: Mapper rejects null or unreported RegisteredTest when building TestResultDTO.
TEST_F(RegisteredTestMapperFixture, RejectsNullOrUnreportedTestInToResultDTO) {
    auto unreported = make_shared<RegisteredTest>(
        L"RT-4", client, laboratory, mixedType,
        list<shared_ptr<TestTypeParameter>>{rbcParam}, L"2026-12-15", L"2026-12-15"
    );
    EXPECT_THROW(RegisteredTestMapper::toResultDTO(nullptr), invalid_argument);
    EXPECT_THROW(RegisteredTestMapper::toResultDTO(unreported), invalid_argument);
}
