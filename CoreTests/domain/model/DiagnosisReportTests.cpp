#include "gtest/gtest.h"

#include <list>
#include <memory>
#include <stdexcept>
#include <string>

#include "domain/dto/ReportDTO.h"
#include "domain/dto/TestForDiagnosisDTO.h"
#include "domain/mappers/DiagnosisReportMapper.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/Diagnosis.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Report.h"
#include "domain/model/TestTypeParameter.h"
#include "domain/parameter/Parameter.h"
#include "domain/testType/TestType.h"

using namespace std;

// =====================================================
// US60 - Domain Entities & Mapper Unit Tests (5 tests)
// =====================================================

class DiagnosisReportFixture : public ::testing::Test {
protected:
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> laboratory;
    shared_ptr<TestTypeParameter> rbcParam;
    shared_ptr<TestTypeParameter> wbcParam;
    shared_ptr<TestType> testType;

    void SetUp() override {
        client = make_shared<Client>(
            L"Alice Johnson", L"12345678", L"1234567890", L"1990-05-15",
            L"Female", L"987654321", L"447700900010", L"alice@example.com"
        );
        laboratory = make_shared<ClinicalAnalysisLaboratory>(
            L"LAB01", L"London - Main Clinic", L"02079460901",
            L"lab01@example.com", L"08:00", L"18:00"
        );
        rbcParam = make_shared<TestTypeParameter>(make_shared<Parameter>(
            L"RBC01", L"Red Blood Cells", L"Red blood cell count",
            L"10^12/L", MetricType::Numeric, 4.2, 5.9
        ));
        wbcParam = make_shared<TestTypeParameter>(make_shared<Parameter>(
            L"WBC01", L"White Blood Cells", L"White blood cell count",
            L"10^9/L", MetricType::Numeric, 4.0, 11.0
        ));
        testType = make_shared<TestType>(
            L"0001", L"NH001", L"Blood collection",
            list<shared_ptr<TestTypeParameter>>{rbcParam, wbcParam}
        );
    }

    shared_ptr<RegisteredTest> createTest(const wstring &testId, bool withResults) const {
        auto test = make_shared<RegisteredTest>(
            testId,
            client,
            laboratory,
            testType,
            list<shared_ptr<TestTypeParameter>>{rbcParam, wbcParam},
            L"2026-12-16",
            L"2026-12-17"
        );
        if (withResults) {
            test->addParameterResult(ParameterResult(
                L"RBC01", L"Red Blood Cells", L"4.9", L"10^12/L",
                L"4.2 - 5.9", L"2026-12-17 10:00"
            ));
            test->addParameterResult(ParameterResult(
                L"WBC01", L"White Blood Cells", L"12.3", L"10^9/L",
                L"4.0 - 11.0", L"2026-12-17 10:05"
            ));
        }
        return test;
    }
};

TEST_F(DiagnosisReportFixture, DiagnosisAndReportValidateAndTrimValidInputs) {
    const Report explicitReport(
        L"  Mild leukocytosis  ",
        L"  Recommend follow-up blood count in two weeks.  ",
        L"  2026-12-17 16:30  "
    );
    EXPECT_EQ(explicitReport.getDiagnosisDescription(), L"Mild leukocytosis");
    EXPECT_EQ(explicitReport.getText(), L"Recommend follow-up blood count in two weeks.");
    EXPECT_EQ(explicitReport.getCreatedAt(), L"2026-12-17 16:30");

    // Empty timestamp defaults to a valid generated YYYY-MM-DD HH:MM timestamp
    const Report autoTimestampReport(L"Normal findings", L"All values within range.", L"");
    EXPECT_TRUE(Report::isValidCreatedAt(autoTimestampReport.getCreatedAt()));
}

TEST_F(DiagnosisReportFixture, RejectsInvalidDiagnosisReportTextTimestampAndParameterResult) {
    // Diagnosis boundaries
    EXPECT_THROW(Diagnosis(L"   "), invalid_argument);
    EXPECT_THROW(Diagnosis(wstring(1001, L'A')), invalid_argument);

    // Report text boundaries
    EXPECT_THROW(Report(L"Valid diagnosis", L"   ", L"2026-12-17 16:00"), invalid_argument);
    EXPECT_THROW(Report(L"Valid diagnosis", wstring(2001, L'B'), L"2026-12-17 16:00"), invalid_argument);

    // Report timestamp format & calendar rules (non-leap Feb 29, hour > 23)
    EXPECT_THROW(Report(L"Valid", L"Valid text", L"2026/12/17 16:00"), invalid_argument);
    EXPECT_THROW(Report(L"Valid", L"Valid text", L"2026-02-29 10:00"), invalid_argument);
    EXPECT_THROW(Report(L"Valid", L"Valid text", L"2026-12-17 24:00"), invalid_argument);

    // ParameterResult requires mandatory fields
    EXPECT_THROW(
        ParameterResult(L"", L"RBC", L"4.8", L"10^12/L", L"4.2 - 5.9", L"2026-12-17 10:00"),
        invalid_argument
    );
}

TEST_F(DiagnosisReportFixture, RegisteredTestEnforcesDiagnosisLifecycleRules) {
    // Test without chemical analysis results cannot be diagnosed
    auto unanalyzed = createTest(L"RT-10", false);
    EXPECT_FALSE(unanalyzed->hasChemicalAnalysisResults());
    EXPECT_FALSE(unanalyzed->isPendingDiagnosis());

    auto firstReport = make_shared<Report>(
        L"Normal blood panel", L"No abnormalities detected.", L"2026-12-17 15:00"
    );
    EXPECT_TRUE(unanalyzed->assignReport(firstReport).isNOK());
    EXPECT_FALSE(unanalyzed->hasReport());

    // Test with chemical analysis results is pending diagnosis and accepts one report
    auto pending = createTest(L"RT-11", true);
    EXPECT_TRUE(pending->isPendingDiagnosis());
    EXPECT_TRUE(pending->assignReport(nullptr).isNOK());
    EXPECT_TRUE(pending->assignReport(firstReport).isOK());
    EXPECT_TRUE(pending->hasReport());
    EXPECT_FALSE(pending->isPendingDiagnosis());
    EXPECT_EQ(pending->getReport()->getDiagnosisDescription(), L"Normal blood panel");

    // Duplicate diagnosis/report must be rejected without overwriting original report
    auto duplicateReport = make_shared<Report>(
        L"Different diagnosis", L"Different report text.", L"2026-12-17 16:00"
    );
    EXPECT_TRUE(pending->assignReport(duplicateReport).isNOK());
    EXPECT_EQ(pending->getReport()->getDiagnosisDescription(), L"Normal blood panel");
}

TEST_F(DiagnosisReportFixture, MapperConvertsTestToTestForDiagnosisDTO) {
    auto test = createTest(L"RT-20", true);
    const TestForDiagnosisDTO dto = DiagnosisReportMapper::toTestForDiagnosisDTO(test);

    EXPECT_EQ(dto.testId, L"RT-20");
    EXPECT_EQ(dto.clientName, L"Alice Johnson");
    EXPECT_EQ(dto.clientCitizenCardNumber, L"12345678");
    EXPECT_EQ(dto.clientTaxIdentificationNumber, L"987654321");
    EXPECT_EQ(dto.laboratoryCode, L"LAB01");
    EXPECT_EQ(dto.testTypeCode, L"0001");
    EXPECT_EQ(dto.dateOfPrescription, L"2026-12-16");
    EXPECT_EQ(dto.sampleCollectionDate, L"2026-12-17");
    ASSERT_EQ(dto.parameterResults.size(), 2u);
    EXPECT_NE(dto.parameterResults[0].find(L"RBC01"), wstring::npos);
    EXPECT_NE(dto.parameterResults[1].find(L"WBC01"), wstring::npos);

    EXPECT_THROW(DiagnosisReportMapper::toTestForDiagnosisDTO(nullptr), invalid_argument);
}

TEST_F(DiagnosisReportFixture, MapperConvertsReportDTOToModelAndBack) {
    const ReportDTO inputDto(
        L"RT-20", L"Elevated WBC", L"Clinical correlation advised.", L"2026-12-17 17:15"
    );
    const shared_ptr<Report> report = DiagnosisReportMapper::toReportModel(inputDto);
    ASSERT_NE(report, nullptr);

    const ReportDTO roundTrip = DiagnosisReportMapper::toReportDTO(L"RT-20", report);
    EXPECT_EQ(roundTrip.testId, L"RT-20");
    EXPECT_EQ(roundTrip.diagnosis, L"Elevated WBC");
    EXPECT_EQ(roundTrip.reportText, L"Clinical correlation advised.");
    EXPECT_EQ(roundTrip.createdAt, L"2026-12-17 17:15");

    EXPECT_THROW(DiagnosisReportMapper::toReportDTO(L"RT-20", nullptr), invalid_argument);
}