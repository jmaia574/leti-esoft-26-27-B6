#include <algorithm>
#include <set>
#include <stdexcept>
#include "gtest/gtest.h"
#include "application/App.h"
#include "application/Bootstrap.h"
#include "controllers/ui/RegisterTestController.h"
#include "controllers/ui/RecordSamplesController.h"

// AC40-2: only authenticated medical lab technicians may access this controller.
TEST(RecordSamplesControllerTests, RejectsInvalidTokensAndUnauthorizedRoles) {
    EXPECT_THROW(RecordSamplesController(L""), invalid_argument);
    EXPECT_THROW(RecordSamplesController(L"UNKNOWN"), invalid_argument);
    EXPECT_THROW(RecordSamplesController(L"RECEPTIONIST"), invalid_argument);
    EXPECT_THROW(RecordSamplesController(L"ADMIN"), invalid_argument);
    EXPECT_THROW(RecordSamplesController(L"CLIENT"), invalid_argument);
    EXPECT_NO_THROW(RecordSamplesController(L"MLT-LAB01"));
    EXPECT_NO_THROW(RecordSamplesController(L"MLT-LAB02"));
}

// AC40-2, AC40-3, AC40-7, AC40-8, AC40-11: real US21 -> US40 flow.
// This integration test uses the shared App Singleton and demonstration catalog.
TEST(RecordSamplesControllerTests, RegistersSamplesForTestsCreatedByUS21UsingAuthenticatedContext) {
    auto &app = App::getInstance();
    auto clients = app.getClientService();
    auto labs = app.getClinicalAnalysisLaboratoryService();
    auto types = app.getTestTypeService();
    auto tests = app.getRegisteredTestService();
    ParameterRepository parameters;
    Bootstrap::load(parameters, *clients, *labs, *types);

    RegisterTestController receptionist(L"RECEPTIONIST");
    RegisteredTestDTO dto(L"12345678", L"LAB01", L"0001", {L"RBC01"},
        L"2026-12-17", L"2026-12-18");
    const wstring firstId = tests->create(dto)->getTestId();
    ASSERT_TRUE(receptionist.createTest(dto));
    ASSERT_TRUE(receptionist.saveCreatedTest().isOK());
    dto.laboratoryCode = L"LAB02";
    const wstring secondId = tests->create(dto)->getTestId();
    ASSERT_TRUE(receptionist.createTest(dto));
    ASSERT_TRUE(receptionist.saveCreatedTest().isOK());
    ASSERT_NE(firstId, secondId);

    RecordSamplesController labOne(L"MLT-LAB01"), labTwo(L"MLT-LAB02");
    auto firstList = labOne.getEligibleTests();
    auto secondList = labTwo.getEligibleTests();
    auto hasId = [](const auto &dtos, const wstring &id) {
        return any_of(dtos.begin(), dtos.end(), [&id](const auto &entry) { return entry.testId == id; });
    };
    ASSERT_TRUE(hasId(firstList, firstId)); EXPECT_FALSE(hasId(firstList, secondId));
    ASSERT_TRUE(hasId(secondList, secondId)); EXPECT_FALSE(hasId(secondList, firstId));
    for (const auto &entry : firstList) {
        if (entry.testId == firstId) {
            EXPECT_EQ(entry.clientName, L"John Doe");
            EXPECT_EQ(entry.citizenCardNumber, L"12345678");
            EXPECT_EQ(entry.testTypeDescription, L"Blood collection");
        }
    }
    // Merely listing a test does not register samples; cancellation in the View
    // is covered by the manual test, not by a simulated controller confirmation.
    EXPECT_TRUE(hasId(labOne.getEligibleTests(), firstId));
    auto firstTests = tests->getEligibleTests(L"LAB01");
    auto secondTests = tests->getEligibleTests(L"LAB02");
    auto first = find_if(firstTests.begin(), firstTests.end(), [&](const auto &t) { return t->getTestId() == firstId; });
    auto second = find_if(secondTests.begin(), secondTests.end(), [&](const auto &t) { return t->getTestId() == secondId; });
    ASSERT_NE(first, firstTests.end()); ASSERT_NE(second, secondTests.end());
    EXPECT_TRUE(labOne.recordSamples(secondId, 2).isNOK());
    EXPECT_TRUE((*second)->getSamples().empty());
    ASSERT_TRUE(labOne.recordSamples(firstId, 3).isOK());
    ASSERT_TRUE(labTwo.recordSamples(secondId, 2).isOK());
    ASSERT_EQ((*first)->getSamples().size(), 3u); ASSERT_EQ((*second)->getSamples().size(), 2u);
    set<wstring> barcodes;
    for (const auto &owner : {*first, *second}) {
        for (const auto &sample : owner->getSamples()) {
            EXPECT_EQ(sample.getEmployeeId(), L"MLT01");
            EXPECT_TRUE(barcodes.insert(sample.getBarcode()).second);
        }
    }
    EXPECT_EQ(barcodes.size(), 5u);
    EXPECT_FALSE(hasId(labOne.getEligibleTests(), firstId));
    EXPECT_FALSE(hasId(labTwo.getEligibleTests(), secondId));
    const auto original = (*first)->getSampleBarcodes();
    EXPECT_TRUE(labOne.recordSamples(firstId, 1).isNOK());
    EXPECT_EQ((*first)->getSampleBarcodes(), original);
}
