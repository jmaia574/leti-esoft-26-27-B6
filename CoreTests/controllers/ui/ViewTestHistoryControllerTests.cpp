#include <list>
#include <memory>
#include <stdexcept>
#include <string>
#include "gtest/gtest.h"
#include "application/App.h"
#include "application/Bootstrap.h"
#include "controllers/ui/ViewTestHistoryController.h"
#include "domain/dto/ClientDTO.h"
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/dto/RegisteredTestDTO.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/Report.h"
#include "domain/parameter/ParameterRepository.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"
#include "infrastructure/barcode/SimulatedBarcodeGenerator.h"

using namespace std;

namespace {

class ViewTestHistoryControllerIntegrationFixture : public ::testing::Test {
protected:
    MemoryRepositoryFactory factory;
    ParameterRepository parameterRepository;
    shared_ptr<ClientService> clientService;
    shared_ptr<ClinicalAnalysisLaboratoryService> labService;
    shared_ptr<TestTypeService> testTypeService;
    shared_ptr<RegisteredTestService> testService;
    unique_ptr<ViewTestHistoryController> controller;

    wstring olderBloodTestId;
    wstring recentCovidTestId;
    wstring pendingTestId;

    void SetUp() override {
        clientService = make_shared<ClientService>(factory.getClientRepository());
        labService = make_shared<ClinicalAnalysisLaboratoryService>(
            factory.getClinicalAnalysisLaboratoryRepository()
        );
        testTypeService = make_shared<TestTypeService>(factory.getTestTypeRepository());
        testService = make_shared<RegisteredTestService>(
            factory.getClientRepository(),
            factory.getClinicalAnalysisLaboratoryRepository(),
            factory.getTestTypeRepository(),
            factory.getRegisteredTestRepository(),
            make_shared<SimulatedBarcodeGenerator>()
        );

        // Reuse Bootstrap to populate parameters, test types, labs, and clients (12345678 & 87654321).
        Bootstrap::load(parameterRepository, *clientService, *labService, *testTypeService);

        // Seed 1 older completed blood test (with numeric reference values) for John Doe (12345678)
        auto olderBlood = testService->create(RegisteredTestDTO(
            L"12345678", L"LAB01", L"0001", {L"RBC01", L"WBC01"},
            L"2026-12-09", L"2026-12-10"
        ));
        olderBlood->addParameterResult(ParameterResult(
            L"RBC01", L"Red Blood Cells", L"4.8", L"10^12/L", L"4.2 - 5.9", L"2026-12-10 09:00"
        ));
        olderBlood->addParameterResult(ParameterResult(
            L"WBC01", L"White Blood Cells", L"6.5", L"10^9/L", L"4.0 - 11.0", L"2026-12-10 09:05"
        ));
        ASSERT_TRUE(olderBlood->assignReport(make_shared<Report>(
            L"Normal hematology", L"All blood parameters are within reference ranges.", L"2026-12-10 15:00"
        )).isOK());
        ASSERT_TRUE(testService->save(olderBlood).isOK());
        olderBloodTestId = olderBlood->getTestId();

        // Seed 1 newer completed COVID test (qualitative parameter without reference range) for John Doe
        auto recentCovid = testService->create(RegisteredTestDTO(
            L"12345678", L"LAB02", L"0002", {L"COV01"},
            L"2026-12-14", L"2026-12-15"
        ));
        recentCovid->addParameterResult(ParameterResult(
            L"COV01", L"SARS-CoV-2", L"Negative", L"Positive/Negative", L"", L"2026-12-15 11:00"
        ));
        ASSERT_TRUE(recentCovid->assignReport(make_shared<Report>(
            L"Negative SARS-CoV-2", L"No viral RNA detected.", L"2026-12-15 14:30"
        )).isOK());
        ASSERT_TRUE(testService->save(recentCovid).isOK());
        recentCovidTestId = recentCovid->getTestId();

        // Seed 1 analyzed test WITHOUT report for John Doe (must be excluded by US31)
        auto pending = testService->create(RegisteredTestDTO(
            L"12345678", L"LAB01", L"0001", {L"PLT01"},
            L"2026-12-16", L"2026-12-17"
        ));
        pending->addParameterResult(ParameterResult(
            L"PLT01", L"Platelets", L"260", L"10^9/L", L"150.0 - 450.0", L"2026-12-17 10:00"
        ));
        ASSERT_TRUE(testService->save(pending).isOK());
        pendingTestId = pending->getTestId();

        controller = make_unique<ViewTestHistoryController>(testService);
    }
};

} // namespace

// AC31-2, AC31-3, AC31-4: Integrated listing returns only completed tests in descending collection date order.
TEST_F(ViewTestHistoryControllerIntegrationFixture, ListsCompletedTestsInDescendingOrderAndExcludesPendingTests) {
    const list<TestSummaryDTO> summaries = controller->getCompletedTests(L"12345678");

    ASSERT_EQ(summaries.size(), 2u);
    EXPECT_EQ(summaries.front().testId, recentCovidTestId);
    EXPECT_EQ(summaries.front().testTypeCode, L"0002");
    EXPECT_EQ(summaries.front().sampleCollectionDate, L"2026-12-15");
    EXPECT_EQ(summaries.back().testId, olderBloodTestId);
    EXPECT_EQ(summaries.back().testTypeCode, L"0001");
    EXPECT_EQ(summaries.back().sampleCollectionDate, L"2026-12-10");
}

// AC31-1, AC31-5: Selecting a test returns sampleCollectionDate, parameters framed with Ref (when defined), and report.
TEST_F(ViewTestHistoryControllerIntegrationFixture, ReturnsSelectedTestResultsWithReferenceValuesAndDiagnosisReport) {
    const TestResultDTO bloodResult = controller->getTestResults(L"12345678", olderBloodTestId);
    EXPECT_EQ(bloodResult.sampleCollectionDate, L"2026-12-10");
    EXPECT_EQ(bloodResult.diagnosis, L"Normal hematology");
    EXPECT_EQ(bloodResult.reportText, L"All blood parameters are within reference ranges.");
    ASSERT_EQ(bloodResult.parameterResults.size(), 2u);
    EXPECT_NE(bloodResult.parameterResults.front().find(L"(Ref: 4.2 - 5.9)"), wstring::npos);

    const TestResultDTO covidResult = controller->getTestResults(L"12345678", recentCovidTestId);
    EXPECT_EQ(covidResult.sampleCollectionDate, L"2026-12-15");
    EXPECT_EQ(covidResult.diagnosis, L"Negative SARS-CoV-2");
    ASSERT_EQ(covidResult.parameterResults.size(), 1u);
    EXPECT_EQ(covidResult.parameterResults.front().find(L"(Ref:"), wstring::npos);
}

// AC31-6 & Alternative 2: Client without completed tests gets empty list; invalid/pending/other-client selection rejected.
TEST_F(ViewTestHistoryControllerIntegrationFixture, ReturnsEmptyListForClientWithNoCompletedTestsAndRejectsInvalidSelection) {
    EXPECT_TRUE(controller->getCompletedTests(L"87654321").empty());
    EXPECT_THROW(controller->getTestResults(L"12345678", pendingTestId), invalid_argument);
    EXPECT_THROW(controller->getTestResults(L"12345678", L"RT-9999"), invalid_argument);
    EXPECT_THROW(controller->getTestResults(L"87654321", olderBloodTestId), invalid_argument);
}

// Runtime integration through App::getInstance() backed by config.ini and MemoryRepositoryFactory.
TEST(ViewTestHistoryControllerAppSingletonTest, ResolvesRegisteredTestServiceThroughAppSingletonAndConfigIni) {
    App &app = App::getInstance();
    auto clients = app.getClientService();
    auto labs = app.getClinicalAnalysisLaboratoryService();
    auto testTypes = app.getTestTypeService();
    auto testService = app.getRegisteredTestService();

    auto client = clients->create(ClientDTO(
        L"US31 Client", L"31313131", L"3131313131", L"1990-01-01",
        L"Female", L"313131313", L"447700903131", L"us31.client@example.com"
    ));
    ASSERT_TRUE(clients->addOrUpdate(client).isOK());

    auto lab = labs->create(ClinicalAnalysisLaboratoryDTO(
        L"LAB31", L"Bristol US31 Lab", L"02079463131", L"lab31@example.com", L"08:00", L"18:00"
    ));
    ASSERT_TRUE(labs->addOrUpdate(lab).isOK());

    auto param = make_shared<TestTypeParameter>(make_shared<Parameter>(
        L"P3101", L"Glucose", L"Blood glucose", L"mg/dL", MetricType::Numeric, 70.0, 99.0
    ));
    auto type = make_shared<TestType>(
        L"3101", L"NH311", L"Blood collection",
        list<shared_ptr<TestTypeParameter>>{param}
    );
    ASSERT_TRUE(testTypes->save(type).isOK());

    auto completed = testService->create(RegisteredTestDTO(
        L"31313131", L"LAB31", L"3101", {L"P3101"}, L"2026-12-10", L"2026-12-11"
    ));
    completed->addParameterResult(ParameterResult(
        L"P3101", L"Glucose", L"88", L"mg/dL", L"70.0 - 99.0", L"2026-12-11 08:30"
    ));
    ASSERT_TRUE(completed->assignReport(make_shared<Report>(
        L"Normal glucose", L"Fasting glucose within reference range.", L"2026-12-11 12:00"
    )).isOK());
    ASSERT_TRUE(testService->save(completed).isOK());

    ViewTestHistoryController defaultController;
    const list<TestSummaryDTO> summaries = defaultController.getCompletedTests(L"31313131");
    ASSERT_EQ(summaries.size(), 1u);
    EXPECT_EQ(summaries.front().testId, completed->getTestId());

    const TestResultDTO result =
        defaultController.getTestResults(L"31313131", summaries.front().testId);
    EXPECT_EQ(result.sampleCollectionDate, L"2026-12-11");
    EXPECT_EQ(result.diagnosis, L"Normal glucose");
    ASSERT_EQ(result.parameterResults.size(), 1u);
    EXPECT_NE(result.parameterResults.front().find(L"(Ref: 70.0 - 99.0)"), wstring::npos);
}
