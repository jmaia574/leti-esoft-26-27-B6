#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <list>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>

#include "domain/dto/ReportDTO.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Report.h"
#include "domain/model/TestTypeParameter.h"
#include "domain/parameter/Parameter.h"
#include "../repositories/RegisteredTestRepositoryMock.h"
#include "domain/services/DiagnosisReportService.h"
#include "NotificationServiceMock.h"
#include "domain/testType/TestType.h"

using namespace std;
using ::testing::_;
using ::testing::Return;
using ::testing::Throw;

// =====================================================
// US60 - DiagnosisReportService Unit Tests (GoogleMock, 5 tests)
// =====================================================

class DiagnosisReportServiceFixture : public ::testing::Test {
protected:
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> laboratory;
    shared_ptr<TestTypeParameter> rbcParam;
    shared_ptr<TestType> testType;

    void SetUp() override {
        client = make_shared<Client>(
            L"John Doe", L"12345678", L"1234567890", L"1992-04-10",
            L"Male", L"987654321", L"447700900001", L"john.doe@example.com"
        );
        laboratory = make_shared<ClinicalAnalysisLaboratory>(
            L"LAB01", L"London - Demo laboratory 1", L"02079460901",
            L"lab01@example.com", L"08:00", L"18:00"
        );
        rbcParam = make_shared<TestTypeParameter>(make_shared<Parameter>(
            L"RBC01", L"Red Blood Cells", L"Red blood cell count",
            L"10^12/L", MetricType::Numeric, 4.2, 5.9
        ));
        testType = make_shared<TestType>(
            L"0001", L"NH001", L"Blood collection",
            list<shared_ptr<TestTypeParameter>>{rbcParam}
        );
    }

    shared_ptr<RegisteredTest> createTest(const wstring &testId,
                                          bool withResults,
                                          bool withReport) const {
        auto test = make_shared<RegisteredTest>(
            testId,
            client,
            laboratory,
            testType,
            list<shared_ptr<TestTypeParameter>>{rbcParam},
            L"2026-12-16",
            L"2026-12-17"
        );
        if (withResults) {
            test->addParameterResult(ParameterResult(
                L"RBC01", L"Red Blood Cells", L"5.0", L"10^12/L",
                L"4.2 - 5.9", L"2026-12-17 11:00"
            ));
        }
        if (withReport) {
            test->assignReport(make_shared<Report>(
                L"Existing diagnosis", L"Existing report text.", L"2026-12-17 12:00"
            ));
        }
        return test;
    }
};

TEST_F(DiagnosisReportServiceFixture, GetTestsPendingDiagnosisAndDetailsMapPendingTests) {
    auto repo = make_shared<RegisteredTestRepositoryMock>();
    auto notifier = make_shared<NotificationServiceMock>();

    EXPECT_THROW(DiagnosisReportService(nullptr, notifier), invalid_argument);
    EXPECT_THROW(DiagnosisReportService(repo, nullptr), invalid_argument);

    DiagnosisReportService service(repo, notifier);

    auto pendingTest = createTest(L"RT-1", true, false);
    auto unanalyzedTest = createTest(L"RT-2", false, false);

    EXPECT_CALL(*repo, getPendingDiagnosis())
        .WillOnce(Return(list<shared_ptr<RegisteredTest>>{pendingTest}));
    EXPECT_CALL(*repo, getById(wstring(L"RT-1")))
        .WillOnce(Return(make_optional(pendingTest)));
    EXPECT_CALL(*repo, getById(wstring(L"RT-2")))
        .WillOnce(Return(make_optional(unanalyzedTest)));
    EXPECT_CALL(*repo, getById(wstring(L"RT-999")))
        .WillOnce(Return(nullopt));

    const auto pendingDtos = service.getTestsPendingDiagnosis();
    ASSERT_EQ(pendingDtos.size(), 1u);
    EXPECT_EQ(pendingDtos.front().testId, L"RT-1");
    EXPECT_EQ(pendingDtos.front().clientName, L"John Doe");

    const auto foundDetails = service.getTestForDiagnosis(L"RT-1");
    ASSERT_TRUE(foundDetails.has_value());
    EXPECT_EQ(foundDetails->parameterResults.size(), 1u);

    EXPECT_FALSE(service.getTestForDiagnosis(L"RT-2").has_value());
    EXPECT_FALSE(service.getTestForDiagnosis(L"RT-999").has_value());
}

TEST_F(DiagnosisReportServiceFixture, CreateDiagnosisAndReportSucceedsPersistsAndNotifiesClient) {
    auto repo = make_shared<RegisteredTestRepositoryMock>();
    auto notifier = make_shared<NotificationServiceMock>();
    DiagnosisReportService service(repo, notifier);

    auto pendingTest = createTest(L"RT-1", true, false);

    EXPECT_CALL(*repo, getById(wstring(L"RT-1")))
        .WillOnce(Return(make_optional(pendingTest)));
    EXPECT_CALL(*repo, save(pendingTest))
        .WillOnce(Return(Result::OK()));
    EXPECT_CALL(*notifier, notifyClientResultsAvailable(
        wstring(L"John Doe"),
        wstring(L"447700900001"),
        wstring(L"john.doe@example.com"),
        wstring(L"RT-1")
    )).WillOnce(Return(Result::OK()));

    const Result result = service.createDiagnosisAndReport(ReportDTO(
        L"RT-1", L"Normal hematology", L"All parameters within reference values.", L"2026-12-17 15:30"
    ));

    EXPECT_TRUE(result.isOK());
    ASSERT_TRUE(pendingTest->hasReport());
    EXPECT_EQ(pendingTest->getReport()->getDiagnosisDescription(), L"Normal hematology");
}

TEST_F(DiagnosisReportServiceFixture, RejectsUnknownTestAndInvalidReportWithoutSavingOrNotifying) {
    auto repo = make_shared<RegisteredTestRepositoryMock>();
    auto notifier = make_shared<NotificationServiceMock>();
    DiagnosisReportService service(repo, notifier);

    auto pendingTest = createTest(L"RT-1", true, false);

    EXPECT_CALL(*repo, getById(wstring(L"RT-404")))
        .WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getById(wstring(L"RT-1")))
        .Times(2)
        .WillRepeatedly(Return(make_optional(pendingTest)));
    EXPECT_CALL(*repo, save(_)).Times(0);
    EXPECT_CALL(*notifier, notifyClientResultsAvailable(_, _, _, _)).Times(0);

    EXPECT_TRUE(service.createDiagnosisAndReport(ReportDTO(L"RT-404", L"Diag", L"Text")).isNOK());
    EXPECT_TRUE(service.createDiagnosisAndReport(ReportDTO(L"RT-1", L"   ", L"Valid text")).isNOK());
    EXPECT_TRUE(service.createDiagnosisAndReport(ReportDTO(L"RT-1", L"Valid", L"Valid text", L"bad-date")).isNOK());
    EXPECT_FALSE(pendingTest->hasReport());
}

TEST_F(DiagnosisReportServiceFixture, RejectsUnanalyzedOrAlreadyDiagnosedTestWithoutSavingOrNotifying) {
    auto repo = make_shared<RegisteredTestRepositoryMock>();
    auto notifier = make_shared<NotificationServiceMock>();
    DiagnosisReportService service(repo, notifier);

    auto unanalyzed = createTest(L"RT-2", false, false);
    auto diagnosed = createTest(L"RT-3", true, true);

    EXPECT_CALL(*repo, getById(wstring(L"RT-2")))
        .WillOnce(Return(make_optional(unanalyzed)));
    EXPECT_CALL(*repo, getById(wstring(L"RT-3")))
        .WillOnce(Return(make_optional(diagnosed)));
    EXPECT_CALL(*repo, save(_)).Times(0);
    EXPECT_CALL(*notifier, notifyClientResultsAvailable(_, _, _, _)).Times(0);

    EXPECT_TRUE(service.createDiagnosisAndReport(ReportDTO(L"RT-2", L"Diag", L"Report text")).isNOK());
    EXPECT_TRUE(service.createDiagnosisAndReport(ReportDTO(L"RT-3", L"New diag", L"New text")).isNOK());
    EXPECT_FALSE(unanalyzed->hasReport());
    EXPECT_EQ(diagnosed->getReport()->getDiagnosisDescription(), L"Existing diagnosis");
}

TEST_F(DiagnosisReportServiceFixture, RollsBackReportOnPersistenceFailureAndReportsNotificationFailure) {
    auto repo = make_shared<RegisteredTestRepositoryMock>();
    auto notifier = make_shared<NotificationServiceMock>();
    DiagnosisReportService service(repo, notifier);

    auto pendingTest = createTest(L"RT-1", true, false);

    EXPECT_CALL(*repo, getById(wstring(L"RT-1")))
        .Times(3)
        .WillRepeatedly(Return(make_optional(pendingTest)));
    EXPECT_CALL(*repo, save(pendingTest))
        .WillOnce(Return(Result::NOK(L"Database write failure.")))
        .WillOnce(Throw(runtime_error("Connection lost")))
        .WillOnce(Return(Result::OK()));
    EXPECT_CALL(*notifier, notifyClientResultsAvailable(_, _, _, _))
        .WillOnce(Return(Result::NOK(L"SMS gateway unavailable.")));

    const ReportDTO dto(L"RT-1", L"Normal findings", L"Report body.", L"2026-12-17 18:00");

    // 1. Repository NOK rolls back report and skips notification
    EXPECT_TRUE(service.createDiagnosisAndReport(dto).isNOK());
    EXPECT_FALSE(pendingTest->hasReport());

    // 2. Repository exception rolls back report and skips notification
    EXPECT_THROW(service.createDiagnosisAndReport(dto), runtime_error);
    EXPECT_FALSE(pendingTest->hasReport());

    // 3. Repository OK + notification failure keeps report persisted and reports failure
    const Result notifyFail = service.createDiagnosisAndReport(dto);
    EXPECT_TRUE(notifyFail.isNOK());
    EXPECT_TRUE(pendingTest->hasReport());
}