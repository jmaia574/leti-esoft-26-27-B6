#include "gtest/gtest.h"

#include <algorithm>
#include <list>
#include <memory>
#include <stdexcept>
#include <string>

#include "application/App.h"
#include "controllers/ui/CreateDiagnosisReportController.h"
#include "domain/dto/ClientDTO.h"
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/dto/RegisteredTestDTO.h"
#include "domain/dto/ReportDTO.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Report.h"
#include "domain/model/TestTypeParameter.h"
#include "domain/parameter/Parameter.h"
#include "domain/services/DiagnosisReportService.h"
#include "domain/testType/TestType.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"
#include "infrastructure/notification/SimulatedNotificationService.h"

using namespace std;

// =====================================================
// US60 - CreateDiagnosisReportController Integration Tests (4 tests)
// =====================================================

class CreateDiagnosisReportControllerFixture : public ::testing::Test {
protected:
    shared_ptr<MemoryRepositoryFactory> repoFactory;
    shared_ptr<RegisteredTestRepository> testRepo;
    shared_ptr<SimulatedNotificationService> notifier;
    shared_ptr<DiagnosisReportService> service;
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> laboratory;
    shared_ptr<TestTypeParameter> rbcParam;
    shared_ptr<TestType> testType;

    void SetUp() override {
        repoFactory = make_shared<MemoryRepositoryFactory>();
        testRepo = repoFactory->getRegisteredTestRepository();
        notifier = make_shared<SimulatedNotificationService>();
        service = make_shared<DiagnosisReportService>(testRepo, notifier);

        client = make_shared<Client>(
            L"Jane Smith", L"87654321", L"0987654321", L"1988-09-15",
            L"Female", L"123456789", L"447700900002", L"jane.smith@example.com"
        );
        laboratory = make_shared<ClinicalAnalysisLaboratory>(
            L"LAB02", L"Manchester - Demo laboratory 2", L"02079460902",
            L"lab02@example.com", L"09:00", L"17:00"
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

    shared_ptr<RegisteredTest> seedTest(const wstring &testId,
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
                L"RBC01", L"Red Blood Cells", L"4.7", L"10^12/L",
                L"4.2 - 5.9", L"2026-12-17 11:30"
            ));
        }
        if (withReport) {
            test->assignReport(make_shared<Report>(
                L"Previous diagnosis", L"Previous report.", L"2026-12-17 12:00"
            ));
        }
        EXPECT_TRUE(testRepo->save(test).isOK());
        return test;
    }
};

TEST_F(CreateDiagnosisReportControllerFixture, RejectsNullServiceInConstructor) {
    EXPECT_THROW(CreateDiagnosisReportController(nullptr), invalid_argument);
}

TEST_F(CreateDiagnosisReportControllerFixture, ListsPendingTestsCreatesReportPersistsAndNotifiesEndToEnd) {
    seedTest(L"RT-100", false, false); // Not analyzed yet
    auto pending = seedTest(L"RT-101", true, false); // Pending diagnosis
    seedTest(L"RT-102", true, true); // Already diagnosed

    CreateDiagnosisReportController controller(service);

    const auto pendingList = controller.getTestsPendingDiagnosis();
    ASSERT_EQ(pendingList.size(), 1u);
    EXPECT_EQ(pendingList.front().testId, L"RT-101");

    const auto details = controller.getTestDetails(L"RT-101");
    ASSERT_TRUE(details.has_value());
    EXPECT_EQ(details->clientName, L"Jane Smith");
    EXPECT_EQ(details->parameterResults.size(), 1u);

    const Result result = controller.createDiagnosisAndReport(ReportDTO(
        L"RT-101",
        L"Normal blood results",
        L"Red blood cell count is within normal reference range.",
        L"2026-12-17 16:45"
    ));
    EXPECT_TRUE(result.isOK());

    // Persisted report removes test from pending list and triggers client notification
    EXPECT_TRUE(controller.getTestsPendingDiagnosis().empty());
    EXPECT_FALSE(controller.getTestDetails(L"RT-101").has_value());
    ASSERT_TRUE(pending->hasReport());
    EXPECT_EQ(pending->getReport()->getDiagnosisDescription(), L"Normal blood results");

    ASSERT_EQ(notifier->getSentNotifications().size(), 1u);
    EXPECT_NE(notifier->getSentNotifications()[0].find(L"RT-101"), wstring::npos);
    EXPECT_NE(notifier->getSentNotifications()[0].find(L"jane.smith@example.com"), wstring::npos);
}

TEST_F(CreateDiagnosisReportControllerFixture, PreventsDuplicateDiagnosisAndRejectsInvalidInputEndToEnd) {
    auto pending = seedTest(L"RT-200", true, false);
    CreateDiagnosisReportController controller(service);

    // Invalid diagnosis leaves test pending and sends no notification
    EXPECT_TRUE(controller.createDiagnosisAndReport(ReportDTO(L"RT-200", L"", L"Report text")).isNOK());
    EXPECT_EQ(controller.getTestsPendingDiagnosis().size(), 1u);
    EXPECT_TRUE(notifier->getSentNotifications().empty());

    // First valid report succeeds
    EXPECT_TRUE(controller.createDiagnosisAndReport(ReportDTO(
        L"RT-200", L"Initial diagnosis", L"Initial report text.", L"2026-12-17 17:00"
    )).isOK());
    ASSERT_EQ(notifier->getSentNotifications().size(), 1u);

    // Second diagnosis for the same test is rejected, original report preserved, no second notification
    EXPECT_TRUE(controller.createDiagnosisAndReport(ReportDTO(
        L"RT-200", L"Second diagnosis", L"Second report text.", L"2026-12-17 17:10"
    )).isNOK());
    EXPECT_EQ(pending->getReport()->getDiagnosisDescription(), L"Initial diagnosis");
    EXPECT_EQ(notifier->getSentNotifications().size(), 1u);
}

TEST_F(CreateDiagnosisReportControllerFixture, IntegratesWithAppSingletonAndSharedRepositories) {
    auto &app = App::getInstance();
    auto clients = app.getClientService();
    auto laboratories = app.getClinicalAnalysisLaboratoryService();
    auto testTypes = app.getTestTypeService();
    auto registeredTests = app.getRegisteredTestService();

    // Seed dedicated US60 entities through the shared App services (US20 + US14 + US10 + US21)
    ASSERT_TRUE(clients->addOrUpdate(clients->create(ClientDTO(
        L"US60 Client", L"60606060", L"6060606060", L"1991-06-10",
        L"Male", L"606060606", L"447700900060", L"us60.client@example.com"
    ))).isOK());

    ASSERT_TRUE(laboratories->addOrUpdate(laboratories->create(ClinicalAnalysisLaboratoryDTO(
        L"L6001", L"US60 Lab", L"02079460960", L"us60.lab@example.com", L"08:00", L"18:00"
    ))).isOK());

    auto paramAssoc = make_shared<TestTypeParameter>(make_shared<Parameter>(
        L"P6001", L"Hemoglobin", L"Hemoglobin concentration",
        L"g/dL", MetricType::Numeric, 13.5, 17.5
    ));
    ASSERT_TRUE(testTypes->save(make_shared<TestType>(
        L"6060", L"NH600", L"Blood collection",
        list<shared_ptr<TestTypeParameter>>{paramAssoc}
    )).isOK());

    auto registeredTest = registeredTests->create(RegisteredTestDTO(
        L"60606060", L"L6001", L"6060", {L"P6001"}, L"2026-12-16", L"2026-12-17"
    ));
    registeredTest->addParameterResult(ParameterResult(
        L"P6001", L"Hemoglobin", L"15.2", L"g/dL", L"13.5 - 17.5", L"2026-12-17 13:00"
    ));
    ASSERT_TRUE(registeredTests->save(registeredTest).isOK());

    const wstring testId = registeredTest->getTestId();

    // Default constructor resolves DiagnosisReportService via App::getInstance()
    CreateDiagnosisReportController controller;
    const auto pending = controller.getTestsPendingDiagnosis();
    EXPECT_TRUE(any_of(pending.begin(), pending.end(), [&testId](const TestForDiagnosisDTO &dto) {
        return dto.testId == testId;
    }));

    const Result result = controller.createDiagnosisAndReport(ReportDTO(
        testId, L"Normal hemoglobin", L"Hemoglobin concentration within reference limits."
    ));
    EXPECT_TRUE(result.isOK());
    EXPECT_TRUE(registeredTest->hasReport());
    EXPECT_FALSE(controller.getTestDetails(testId).has_value());
}