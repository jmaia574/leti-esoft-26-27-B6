#include <list>
#include <memory>
#include <optional>
#include <string>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Report.h"
#include "../repositories/RegisteredTestRepositoryMock.h"
#include "domain/services/RegisteredTestService.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"
#include "infrastructure/barcode/SimulatedBarcodeGenerator.h"

using namespace std;
using ::testing::Return;
using ::testing::StrictMock;

namespace {

class ViewTestHistoryServiceFixture : public ::testing::Test {
protected:
    MemoryRepositoryFactory factory;
    shared_ptr<StrictMock<RegisteredTestRepositoryMock>> mockTestRepo;
    shared_ptr<RegisteredTestService> service;
    shared_ptr<Client> clientA;
    shared_ptr<Client> clientB;
    shared_ptr<ClinicalAnalysisLaboratory> laboratory;
    shared_ptr<TestType> bloodType;
    shared_ptr<TestTypeParameter> rbcParam;

    void SetUp() override {
        mockTestRepo = make_shared<StrictMock<RegisteredTestRepositoryMock>>();
        service = make_shared<RegisteredTestService>(
            factory.getClientRepository(),
            factory.getClinicalAnalysisLaboratoryRepository(),
            factory.getTestTypeRepository(),
            mockTestRepo,
            make_shared<SimulatedBarcodeGenerator>()
        );

        clientA = make_shared<Client>(
            L"John Doe", L"12345678", L"1234567890", L"1992-04-10",
            L"Male", L"987654321", L"447700900001", L"john@example.com"
        );
        clientB = make_shared<Client>(
            L"Jane Smith", L"87654321", L"0987654321", L"1988-09-15",
            L"Female", L"123456789", L"447700900002", L"jane@example.com"
        );
        laboratory = make_shared<ClinicalAnalysisLaboratory>(
            L"LAB01", L"London", L"02079460901", L"lab01@example.com", L"08:00", L"18:00"
        );
        rbcParam = make_shared<TestTypeParameter>(make_shared<Parameter>(
            L"RBC01", L"Red Blood Cells", L"Red blood cell count",
            L"10^12/L", MetricType::Numeric, 4.2, 5.9
        ));
        bloodType = make_shared<TestType>(
            L"0001", L"NH001", L"Blood collection",
            list<shared_ptr<TestTypeParameter>>{rbcParam}
        );
    }

    shared_ptr<RegisteredTest> makeTest(const wstring &testId,
                                        const shared_ptr<Client> &owner,
                                        const wstring &collectionDate,
                                        bool withReport) const {
        auto test = make_shared<RegisteredTest>(
            testId, owner, laboratory, bloodType,
            list<shared_ptr<TestTypeParameter>>{rbcParam},
            collectionDate, collectionDate
        );
        test->addParameterResult(ParameterResult(
            L"RBC01", L"Red Blood Cells", L"4.9", L"10^12/L", L"4.2 - 5.9", collectionDate + L" 10:00"
        ));
        if (withReport) {
            EXPECT_TRUE(test->assignReport(make_shared<Report>(
                L"Normal", L"Within normal range.", collectionDate + L" 14:00"
            )).isOK());
        }
        return test;
    }
};

} // namespace

// AC31-2, AC31-4: Excludes tests without a Specialist Doctor report and sorts descending by sampleCollectionDate.
TEST_F(ViewTestHistoryServiceFixture, ReturnsOnlyCompletedTestsSortedByCollectionDateDescending) {
    auto pending = makeTest(L"RT-10", clientA, L"2026-12-18", false);
    auto older = makeTest(L"RT-11", clientA, L"2026-12-05", true);
    auto newest = makeTest(L"RT-12", clientA, L"2026-12-15", true);
    auto middle = makeTest(L"RT-13", clientA, L"2026-12-10", true);

    EXPECT_CALL(*mockTestRepo, getByClientCitizenCardNumber(wstring(L"12345678")))
        .WillOnce(Return(list<shared_ptr<RegisteredTest>>{pending, older, newest, middle}));

    const list<shared_ptr<RegisteredTest>> result =
        service->getCompletedTestsByClient(L" 12345678 ");

    ASSERT_EQ(result.size(), 3u);
    auto it = result.begin();
    EXPECT_EQ((*it++)->getTestId(), L"RT-12");
    EXPECT_EQ((*it++)->getTestId(), L"RT-13");
    EXPECT_EQ((*it++)->getTestId(), L"RT-11");
}

// AC31-2, AC31-4: Tests with equal sampleCollectionDate are all returned with no tie-breaking error.
TEST_F(ViewTestHistoryServiceFixture, AcceptsEqualSampleCollectionDatesWithoutTieBreakingError) {
    auto first = makeTest(L"RT-20", clientA, L"2026-12-12", true);
    auto second = makeTest(L"RT-21", clientA, L"2026-12-12", true);
    auto newer = makeTest(L"RT-22", clientA, L"2026-12-16", true);

    EXPECT_CALL(*mockTestRepo, getByClientCitizenCardNumber(wstring(L"12345678")))
        .WillOnce(Return(list<shared_ptr<RegisteredTest>>{first, second, newer}));

    const list<shared_ptr<RegisteredTest>> result =
        service->getCompletedTestsByClient(L"12345678");

    ASSERT_EQ(result.size(), 3u);
    EXPECT_EQ(result.front()->getTestId(), L"RT-22");
}

// AC31-6: Returns empty list when client has only unreported tests or none.
TEST_F(ViewTestHistoryServiceFixture, ReturnsEmptyListWhenNoCompletedTestsExist) {
    auto pending = makeTest(L"RT-30", clientA, L"2026-12-17", false);

    EXPECT_CALL(*mockTestRepo, getByClientCitizenCardNumber(wstring(L"12345678")))
        .WillOnce(Return(list<shared_ptr<RegisteredTest>>{pending}));

    EXPECT_TRUE(service->getCompletedTestsByClient(L"12345678").empty());
    EXPECT_TRUE(service->getCompletedTestsByClient(L"   ").empty());
}

// AC31-5: Retrieves a specific completed test belonging to the authenticated client.
TEST_F(ViewTestHistoryServiceFixture, RetrievesCompletedTestByIdForOwningClient) {
    auto completed = makeTest(L"RT-40", clientA, L"2026-12-15", true);

    EXPECT_CALL(*mockTestRepo, getById(wstring(L"RT-40")))
        .WillOnce(Return(make_optional<shared_ptr<RegisteredTest>>(completed)));

    const shared_ptr<RegisteredTest> found =
        service->getCompletedTestById(L"12345678", L"RT-40");

    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getTestId(), L"RT-40");
}

// AC31-3, AC31-4: Rejects unreported tests, tests belonging to another client, and unknown IDs.
TEST_F(ViewTestHistoryServiceFixture, RejectsUnreportedOrOtherClientTestById) {
    auto unreported = makeTest(L"RT-41", clientA, L"2026-12-15", false);
    auto otherClientsTest = makeTest(L"RT-42", clientB, L"2026-12-15", true);

    EXPECT_CALL(*mockTestRepo, getById(wstring(L"RT-41")))
        .WillOnce(Return(make_optional<shared_ptr<RegisteredTest>>(unreported)));
    EXPECT_CALL(*mockTestRepo, getById(wstring(L"RT-42")))
        .WillOnce(Return(make_optional<shared_ptr<RegisteredTest>>(otherClientsTest)));
    EXPECT_CALL(*mockTestRepo, getById(wstring(L"RT-99")))
        .WillOnce(Return(nullopt));

    EXPECT_EQ(service->getCompletedTestById(L"12345678", L"RT-41"), nullptr);
    EXPECT_EQ(service->getCompletedTestById(L"12345678", L"RT-42"), nullptr);
    EXPECT_EQ(service->getCompletedTestById(L"12345678", L"RT-99"), nullptr);
}
