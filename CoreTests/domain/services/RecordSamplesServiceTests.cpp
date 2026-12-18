#include <set>
#include <stdexcept>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "application/Bootstrap.h"
#include "domain/services/RegisteredTestService.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"
#include "infrastructure/barcode/SimulatedBarcodeGenerator.h"

namespace {
class BarcodeGeneratorMock : public BarcodeGenerator {
public:
    MOCK_METHOD(wstring, generateBarcode, (), (override));
};

// Keep the real in-memory storage and queries; simulate only persistence failure.
class SaveFailureRepositoryMock : public MemoryRegisteredTestRepository {
public:
    MOCK_METHOD(Result, save, (shared_ptr<RegisteredTest>), (override));
};

class RecordSamplesServiceFixture : public ::testing::Test {
protected:
    MemoryRepositoryFactory factory;
    ParameterRepository parameters;
    shared_ptr<RegisteredTestRepository> repo = factory.getRegisteredTestRepository();
    shared_ptr<BarcodeGenerator> generator = make_shared<SimulatedBarcodeGenerator>();
    shared_ptr<RegisteredTestService> service;

    void SetUp() override {
        ClientService clients(factory.getClientRepository());
        ClinicalAnalysisLaboratoryService labs(factory.getClinicalAnalysisLaboratoryRepository());
        TestTypeService types(factory.getTestTypeRepository());
        Bootstrap::load(parameters, clients, labs, types);
        service = makeService(repo, generator);
    }

    shared_ptr<RegisteredTestService> makeService(
        shared_ptr<RegisteredTestRepository> repository,
        shared_ptr<BarcodeGenerator> barcodeGenerator) {
        return make_shared<RegisteredTestService>(factory.getClientRepository(),
            factory.getClinicalAnalysisLaboratoryRepository(), factory.getTestTypeRepository(),
            repository, barcodeGenerator);
    }

    shared_ptr<RegisteredTest> createTest(const wstring &lab = L"LAB01") {
        return service->create(RegisteredTestDTO(L"12345678", lab, L"0001", {L"RBC01"},
            L"2026-12-17", L"2026-12-18"));
    }
};
}

// AC40-3: filter by both laboratory and absence of samples.
TEST_F(RecordSamplesServiceFixture, ListsOnlyEligibleTestsAtCurrentLaboratory) {
    EXPECT_TRUE(service->getEligibleTests(L"LAB01").empty());
    auto first = createTest(); ASSERT_TRUE(service->save(first).isOK());
    auto second = createTest(L"LAB02"); ASSERT_TRUE(service->save(second).isOK());
    auto collected = createTest(); ASSERT_TRUE(service->save(collected).isOK());
    ASSERT_TRUE(service->recordSamples(collected->getTestId(), 1, L"MLT01", L"LAB01").isOK());
    EXPECT_EQ(service->getEligibleTests(L"LAB01"), (list<shared_ptr<RegisteredTest>>{first}));
    EXPECT_EQ(service->getEligibleTests(L"LAB02"), (list<shared_ptr<RegisteredTest>>{second}));
    EXPECT_TRUE(service->getEligibleTests(L"LAB99").empty());
}

// AC40-1, AC40-7, AC40-9, AC40-11; barcode-to-test association for future US50.
TEST_F(RecordSamplesServiceFixture, RecordsAllSamplesWithUniqueBarcodesAcrossServicesAndLaboratories) {
    auto first = createTest(); ASSERT_TRUE(service->save(first).isOK());
    auto second = createTest(L"LAB02"); ASSERT_TRUE(service->save(second).isOK());
    auto otherService = makeService(repo, generator);
    ASSERT_TRUE(service->recordSamples(first->getTestId(), 3, L"MLT01", L"LAB01").isOK());
    ASSERT_TRUE(otherService->recordSamples(second->getTestId(), 2, L"MLT01", L"LAB02").isOK());
    auto storedFirst = repo->getById(first->getTestId());
    auto storedSecond = repo->getById(second->getTestId());
    ASSERT_TRUE(storedFirst.has_value()); ASSERT_TRUE(storedSecond.has_value());
    ASSERT_EQ(*storedFirst, first); ASSERT_EQ(*storedSecond, second);
    ASSERT_EQ(first->getSamples().size(), 3u); ASSERT_EQ(second->getSamples().size(), 2u);
    set<wstring> codes;
    for (const auto &owner : {first, second}) {
        for (const auto &sample : owner->getSamples()) {
            EXPECT_TRUE(codes.insert(sample.getBarcode()).second);
            EXPECT_EQ(sample.getEmployeeId(), L"MLT01");
            int matches = 0;
            for (const auto &candidate : repo->getAll()) {
                for (const auto &storedSample : candidate->getSamples()) {
                    if (storedSample.getBarcode() == sample.getBarcode()) {
                        ++matches;
                        EXPECT_EQ(candidate, owner);
                    }
                }
            }
            EXPECT_EQ(matches, 1);
        }
    }
    EXPECT_EQ(codes.size(), 5u);
}

// AC40-3, AC40-6, AC40-8: revalidation must precede any generator call.
TEST_F(RecordSamplesServiceFixture, RejectsIneligibleOrInvalidRequestsBeforeGeneratingBarcodes) {
    auto test = createTest(); ASSERT_TRUE(service->save(test).isOK());
    auto mock = make_shared<::testing::StrictMock<BarcodeGeneratorMock>>();
    auto guarded = makeService(repo, mock);
    EXPECT_CALL(*mock, generateBarcode()).Times(0);
    EXPECT_TRUE(guarded->recordSamples(test->getTestId(), 0, L"MLT01", L"LAB01").isNOK());
    EXPECT_TRUE(guarded->recordSamples(test->getTestId(), -1, L"MLT01", L"LAB01").isNOK());
    EXPECT_TRUE(guarded->recordSamples(test->getTestId(), 2, L"MLT01", L"LAB02").isNOK());
    EXPECT_TRUE(guarded->recordSamples(L"MISSING", 2, L"MLT01", L"LAB01").isNOK());
    EXPECT_TRUE(guarded->recordSamples(test->getTestId(), 2, L" ", L"LAB01").isNOK());
    ASSERT_TRUE(test->getSamples().empty());
    ASSERT_TRUE(service->recordSamples(test->getTestId(), 1, L"MLT01", L"LAB01").isOK());
    const auto original = test->getSampleBarcodes();
    EXPECT_TRUE(guarded->recordSamples(test->getTestId(), 2, L"MLT01", L"LAB01").isNOK());
    EXPECT_EQ(test->getSampleBarcodes(), original);
}

// AC40-13: fail after one successful external API call.
TEST_F(RecordSamplesServiceFixture, LeavesTestUnchangedWhenBarcodeGenerationThrows) {
    auto test = createTest(); ASSERT_TRUE(service->save(test).isOK());
    auto mock = make_shared<::testing::StrictMock<BarcodeGeneratorMock>>();
    EXPECT_CALL(*mock, generateBarcode())
        .WillOnce(::testing::Return(wstring(L"FIRST")))
        .WillOnce(::testing::Throw(runtime_error("Simulated API failure")));
    EXPECT_TRUE(makeService(repo, mock)->recordSamples(test->getTestId(), 3, L"MLT01", L"LAB01").isNOK());
    EXPECT_TRUE(test->getSamples().empty());
    EXPECT_EQ(repo->getById(test->getTestId()).value()->getSamples().size(), 0u);
    EXPECT_EQ(service->getEligibleTests(L"LAB01"), (list<shared_ptr<RegisteredTest>>{test}));
}

// AC40-1, AC40-13: duplicates both within one batch and across laboratories.
TEST_F(RecordSamplesServiceFixture, RejectsDuplicateGeneratedBarcodesWithoutChangingExistingSamples) {
    auto first = createTest(L"LAB02"); ASSERT_TRUE(service->save(first).isOK());
    ASSERT_TRUE(service->recordSamples(first->getTestId(), 1, L"MLT01", L"LAB02").isOK());
    auto target = createTest(); ASSERT_TRUE(service->save(target).isOK());
    const auto original = first->getSampleBarcodes();
    auto mock = make_shared<::testing::StrictMock<BarcodeGeneratorMock>>();
    EXPECT_CALL(*mock, generateBarcode())
        .WillOnce(::testing::Return(wstring(L"NEW-1")))
        .WillOnce(::testing::Return(wstring(L"NEW-1")))
        .WillOnce(::testing::Return(original.front()));
    auto guarded = makeService(repo, mock);
    EXPECT_TRUE(guarded->recordSamples(target->getTestId(), 2, L"MLT01", L"LAB01").isNOK());
    EXPECT_TRUE(target->getSamples().empty());
    EXPECT_TRUE(guarded->recordSamples(target->getTestId(), 1, L"MLT01", L"LAB01").isNOK());
    EXPECT_TRUE(target->getSamples().empty());
    EXPECT_EQ(first->getSampleBarcodes(), original);
}

// AC40-13: all codes are generated, but creation of a later Sample fails.
TEST_F(RecordSamplesServiceFixture, LeavesTestUnchangedWhenSampleCreationFails) {
    auto test = createTest(); ASSERT_TRUE(service->save(test).isOK());
    auto mock = make_shared<::testing::StrictMock<BarcodeGeneratorMock>>();
    EXPECT_CALL(*mock, generateBarcode())
        .WillOnce(::testing::Return(wstring(L"VALID")))
        .WillOnce(::testing::Return(wstring(L"")));
    EXPECT_TRUE(makeService(repo, mock)->recordSamples(test->getTestId(), 2, L"MLT01", L"LAB01").isNOK());
    EXPECT_TRUE(test->getSamples().empty());
    EXPECT_EQ(service->getEligibleTests(L"LAB01"), (list<shared_ptr<RegisteredTest>>{test}));
}

// AC40-13, DD40-06: failure returned by save, after association, must roll back.
TEST_F(RecordSamplesServiceFixture, RollsBackWhenPersistenceReturnsFailureAndAllowsRetry) {
    auto test = createTest();
    auto failingRepo = make_shared<::testing::StrictMock<SaveFailureRepositoryMock>>();
    ASSERT_TRUE((failingRepo->MemoryRepository<RegisteredTest, RegisteredTestId>::save(test).isOK()));
    auto guarded = makeService(failingRepo, generator);
    EXPECT_CALL(*failingRepo, save(test)).WillOnce(::testing::Invoke(
        [](shared_ptr<RegisteredTest> pending) {
            EXPECT_EQ(pending->getSamples().size(), 3u);
            return Result::NOK(L"Persistence failed.");
        }));
    const auto result = guarded->recordSamples(test->getTestId(), 3, L"MLT01", L"LAB01");
    EXPECT_TRUE(result.isNOK()); EXPECT_EQ(result.getMessage(), L"Persistence failed.");
    ASSERT_TRUE(test->getSamples().empty());
    EXPECT_TRUE(failingRepo->getById(test->getTestId()).value()->getSamples().empty());
    EXPECT_EQ(guarded->getEligibleTests(L"LAB01"), (list<shared_ptr<RegisteredTest>>{test}));
    EXPECT_CALL(*failingRepo, save(test)).WillOnce(::testing::Return(Result::OK()));
    ASSERT_TRUE(guarded->recordSamples(test->getTestId(), 2, L"MLT01", L"LAB01").isOK());
    EXPECT_EQ(test->getSamples().size(), 2u);
}

// AC40-13, DD40-06: exceptions from persistence must also roll back.
TEST_F(RecordSamplesServiceFixture, RollsBackWhenPersistenceThrows) {
    auto test = createTest();
    auto failingRepo = make_shared<::testing::StrictMock<SaveFailureRepositoryMock>>();
    ASSERT_TRUE((failingRepo->MemoryRepository<RegisteredTest, RegisteredTestId>::save(test).isOK()));
    auto guarded = makeService(failingRepo, generator);
    EXPECT_CALL(*failingRepo, save(test)).WillOnce(::testing::Invoke(
        [](shared_ptr<RegisteredTest> pending) -> Result {
            EXPECT_EQ(pending->getSamples().size(), 2u);
            throw runtime_error("Simulated persistence exception");
        }));
    EXPECT_TRUE(guarded->recordSamples(test->getTestId(), 2, L"MLT01", L"LAB01").isNOK());
    EXPECT_TRUE(test->getSamples().empty());
    EXPECT_TRUE(failingRepo->getById(test->getTestId()).value()->getSamples().empty());
    EXPECT_EQ(guarded->getEligibleTests(L"LAB01"), (list<shared_ptr<RegisteredTest>>{test}));
}
