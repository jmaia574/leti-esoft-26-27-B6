#include <algorithm>
#include <memory>
#include <stdexcept>
#include "gtest/gtest.h"
#include "application/App.h"
#include "controllers/ui/RegisterTestController.h"

TEST(RegisterTestControllerTests, RejectsUnauthorizedRoles) {
    EXPECT_THROW(RegisterTestController(L""), invalid_argument);
    EXPECT_THROW(RegisterTestController(L"ADMIN"), invalid_argument);
    EXPECT_THROW(RegisterTestController(L"CLIENT"), invalid_argument);
    EXPECT_NO_THROW(RegisterTestController(L"RECEPTIONIST"));
}

// AC21-2, AC21-3, AC21-4, AC21-7, AC21-8, AC21-10, AC21-11.
// This integration test uses dedicated data in the shared App repositories.
TEST(RegisterTestControllerTests, ListsDataAndPersistsOnlyConfirmedCurrentDraft) {
    auto &app = App::getInstance();
    auto clients = app.getClientService();
    auto laboratories = app.getClinicalAnalysisLaboratoryService();
    auto types = app.getTestTypeService();
    auto tests = app.getRegisteredTestService();
    const ClientDTO clientDto(L"US21 Test Client", L"21212121", L"2121212121",
        L"1992-04-10", L"Male", L"212121212", L"447700900021", L"us21@example.com");
    ASSERT_TRUE(clients->addOrUpdate(clients->create(clientDto)).isOK());
    ASSERT_TRUE(laboratories->addOrUpdate(laboratories->create(ClinicalAnalysisLaboratoryDTO(
        L"T2101", L"US21 Test Laboratory", L"02079460921", L"us21lab@example.com", L"08:00", L"18:00"))).isOK());
    auto association = make_shared<TestTypeParameter>(make_shared<Parameter>(L"T2101",
        L"Test parameter", L"Test parameter", L"Positive/Negative", MetricType::Qualitative));
    ASSERT_TRUE(types->save(make_shared<TestType>(L"2121", L"T2101", L"Swab collection",
        list<shared_ptr<TestTypeParameter>>{association})).isOK());
    RegisteredTestDTO dto(L"21212121", L"T2101", L"2121", {L"T2101"}, L"2026-12-17", L"2026-12-18");
    const auto availableId = tests->create(dto)->getTestId();
    {
        RegisterTestController cancelled(L"RECEPTIONIST");
        EXPECT_TRUE(cancelled.identifyClient(dto.citizenCardNumber));
        EXPECT_FALSE(cancelled.identifyClient(L"99999999"));
        const auto labs = cancelled.getLaboratories();
        EXPECT_TRUE(any_of(labs.begin(), labs.end(), [](const auto &lab) { return lab.code == L"T2101"; }));
        const auto testTypes = cancelled.getTestTypes();
        EXPECT_TRUE(any_of(testTypes.begin(), testTypes.end(), [](const auto &type) { return type.internalCode == L"2121"; }));
        const auto parameters = cancelled.getParameters(dto.testTypeInternalCode);
        ASSERT_EQ(parameters.size(), 1u);
        EXPECT_EQ(parameters.front().parameterID, L"T2101");
        EXPECT_TRUE(cancelled.saveCreatedTest().isNOK());
        ASSERT_TRUE(cancelled.createTest(dto));
        EXPECT_EQ(tests->create(dto)->getTestId(), availableId);
    } // Leaving the view without confirmation discards the controller's draft.
    EXPECT_EQ(tests->create(dto)->getTestId(), availableId);
    RegisterTestController controller(L"RECEPTIONIST");
    ASSERT_TRUE(controller.createTest(dto));
    auto invalid = dto;
    invalid.parameterIDs.clear();
    EXPECT_FALSE(controller.createTest(invalid));
    EXPECT_TRUE(controller.saveCreatedTest().isNOK());
    EXPECT_EQ(tests->create(dto)->getTestId(), availableId);
    dto.sampleCollectionDate = L"2026-12-19";
    ASSERT_TRUE(controller.createTest(dto));
    EXPECT_EQ(tests->create(dto)->getTestId(), availableId);
    ASSERT_TRUE(controller.saveCreatedTest().isOK());
    EXPECT_NE(tests->create(dto)->getTestId(), availableId);
    EXPECT_TRUE(controller.saveCreatedTest().isNOK());
}
