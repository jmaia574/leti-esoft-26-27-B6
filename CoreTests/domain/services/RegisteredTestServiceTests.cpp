#include <memory>
#include <stdexcept>
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "domain/services/RegisteredTestService.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"
#include "infrastructure/barcode/SimulatedBarcodeGenerator.h"

class RegisteredTestServiceFixture : public ::testing::Test {
protected:
    MemoryRepositoryFactory factory;
    shared_ptr<BarcodeGenerator> barcodeGenerator = make_shared<SimulatedBarcodeGenerator>();
    shared_ptr<RegisteredTestRepository> repo;
    shared_ptr<RegisteredTestService> service;
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> laboratory;
    shared_ptr<TestType> testType;
    shared_ptr<TestTypeParameter> rbc, wbc, cov;

    void SetUp() override {
        repo = factory.getRegisteredTestRepository();
        client = make_shared<Client>(L"John Doe", L"12345678", L"1234567890",
            L"1992-04-10", L"Male", L"987654321", L"447700900001", L"john@example.com");
        laboratory = make_shared<ClinicalAnalysisLaboratory>(L"LAB01", L"London",
            L"02079460901", L"lab01@example.com", L"08:00", L"18:00");
        rbc = make_shared<TestTypeParameter>(make_shared<Parameter>(L"RBC01", L"Red Blood Cells",
            L"Red blood cell count", L"10^12/L", MetricType::Numeric, 4.2, 5.9));
        wbc = make_shared<TestTypeParameter>(make_shared<Parameter>(L"WBC01", L"White Blood Cells",
            L"White blood cell count", L"10^9/L", MetricType::Numeric, 4.0, 11.0));
        cov = make_shared<TestTypeParameter>(make_shared<Parameter>(L"COV01", L"SARS-CoV-2",
            L"Virus detection", L"Positive/Negative", MetricType::Qualitative));
        testType = make_shared<TestType>(L"0001", L"NH001", L"Blood collection",
            list<shared_ptr<TestTypeParameter>>{rbc, wbc});
        auto swab = make_shared<TestType>(L"0002", L"NH002", L"Swab collection",
            list<shared_ptr<TestTypeParameter>>{cov});
        ASSERT_TRUE(factory.getClientRepository()->save(client).isOK());
        ASSERT_TRUE(factory.getClinicalAnalysisLaboratoryRepository()->save(laboratory).isOK());
        ASSERT_TRUE(factory.getTestTypeRepository()->save(testType).isOK());
        ASSERT_TRUE(factory.getTestTypeRepository()->save(swab).isOK());
        service = make_shared<RegisteredTestService>(factory.getClientRepository(),
            factory.getClinicalAnalysisLaboratoryRepository(), factory.getTestTypeRepository(), repo, barcodeGenerator);
    }

    RegisteredTestDTO validDto() const {
        return RegisteredTestDTO(L"12345678", L"LAB01", L"0001", {L"RBC01", L"WBC01"},
                                 L"2026-12-17", L"2026-12-18");
    }
};

// AC21-1, AC21-3, AC21-5, AC21-7, AC21-8, AC21-9, AC21-10
TEST_F(RegisteredTestServiceFixture, CreatesAndPersistsOnlyWhenSaved) {
    auto test = service->create(validDto());
    ASSERT_NE(test, nullptr);
    EXPECT_EQ(test->getClient(), client);
    EXPECT_EQ(test->getLaboratory(), laboratory);
    EXPECT_EQ(test->getTestType(), testType);
    EXPECT_EQ(test->getSelectedParameters(), (list<shared_ptr<TestTypeParameter>>{rbc, wbc}));
    EXPECT_EQ(test->getDateOfPrescription(), L"2026-12-17");
    EXPECT_EQ(test->getSampleCollectionDate(), L"2026-12-18");
    EXPECT_TRUE(repo->isEmpty());
    EXPECT_FALSE(repo->getById(test->getId()).has_value());
    ASSERT_TRUE(service->save(test).isOK());
    EXPECT_EQ(repo->count(), 1);
    auto stored = repo->getById(test->getId());
    ASSERT_TRUE(stored.has_value());
    EXPECT_EQ(*stored, test);
}

// AC21-1, AC21-4, AC21-7
TEST_F(RegisteredTestServiceFixture, RejectsUnknownClientLaboratoryOrTestType) {
    auto dto = validDto();
    dto.citizenCardNumber = L"99999999";
    EXPECT_THROW(service->create(dto), invalid_argument);
    dto = validDto();
    dto.laboratoryCode = L"LAB99";
    EXPECT_THROW(service->create(dto), invalid_argument);
    dto = validDto();
    dto.testTypeInternalCode = L"9999";
    EXPECT_THROW(service->create(dto), invalid_argument);
    EXPECT_TRUE(repo->isEmpty());
}

// AC21-8, AC21-9
TEST_F(RegisteredTestServiceFixture, RejectsEmptySelectionAndParameterFromAnotherTestType) {
    auto dto = validDto();
    dto.parameterIDs.clear();
    EXPECT_THROW(service->create(dto), invalid_argument);
    dto.parameterIDs = {L"RBC01", L"COV01"};
    EXPECT_THROW(service->create(dto), invalid_argument);
    EXPECT_TRUE(repo->isEmpty());
}

// AC21-5, AC21-6
TEST_F(RegisteredTestServiceFixture, RejectsMissingInvalidAndReversedDates) {
    auto dto = validDto();
    dto.prescriptionDate.clear();
    EXPECT_THROW(service->create(dto), invalid_argument);
    dto = validDto();
    dto.sampleCollectionDate.clear();
    EXPECT_THROW(service->create(dto), invalid_argument);
    dto.sampleCollectionDate = L"2026-12-16";
    EXPECT_THROW(service->create(dto), invalid_argument);
    dto.sampleCollectionDate = L"2027-02-29";
    EXPECT_THROW(service->create(dto), invalid_argument);
    EXPECT_TRUE(repo->isEmpty());
}

// AC21-6, AC21-9: valid boundary cases.
TEST_F(RegisteredTestServiceFixture, AcceptsSameDayAndSinglePrescribedParameter) {
    auto dto = validDto();
    dto.prescriptionDate = L"2024-02-29";
    dto.sampleCollectionDate = L"2024-02-29";
    dto.parameterIDs = {L"WBC01"};
    auto test = service->create(dto);
    ASSERT_NE(test, nullptr);
    EXPECT_EQ(test->getDateOfPrescription(), test->getSampleCollectionDate());
    EXPECT_EQ(test->getSelectedParameters(), (list<shared_ptr<TestTypeParameter>>{wbc}));
    EXPECT_TRUE(service->save(test).isOK());
}

// The domain protects its invariants even when bypassing the service.
TEST_F(RegisteredTestServiceFixture, DomainRejectsInvalidAssociationsAndDates) {
    EXPECT_THROW(RegisteredTest(L"RT-1", client, laboratory, testType,
        (list<shared_ptr<TestTypeParameter>>{cov}), L"2026-12-17", L"2026-12-18"), invalid_argument);
    EXPECT_THROW(RegisteredTest(L"RT-1", client, laboratory, testType,
        (list<shared_ptr<TestTypeParameter>>{rbc}), L"2026-12-18", L"2026-12-17"), invalid_argument);
    EXPECT_TRUE(repo->isEmpty());
}

TEST_F(RegisteredTestServiceFixture, GeneratesDifferentIdsForSavedTests) {
    auto first = service->create(validDto());
    ASSERT_TRUE(service->save(first).isOK());
    RegisteredTestService anotherService(factory.getClientRepository(),
        factory.getClinicalAnalysisLaboratoryRepository(), factory.getTestTypeRepository(), repo, barcodeGenerator);
    auto second = anotherService.create(validDto());
    ASSERT_NE(second->getTestId(), first->getTestId());
    ASSERT_TRUE(anotherService.save(second).isOK());
    EXPECT_EQ(repo->count(), 2);
}

namespace {
class RegisteredTestRepositoryMock : public RegisteredTestRepository {
public:
    MOCK_METHOD(Result, save, (shared_ptr<RegisteredTest>), (override));
    MOCK_METHOD(Result, remove, (shared_ptr<RegisteredTest>), (override));
    MOCK_METHOD(list<shared_ptr<RegisteredTest>>, getAll, (), (override));
    MOCK_METHOD(optional<shared_ptr<RegisteredTest>>, getById, (shared_ptr<RegisteredTestId>), (override));
    MOCK_METHOD(optional<shared_ptr<RegisteredTest>>, getById, (const wstring &), (override));
    MOCK_METHOD(list<shared_ptr<RegisteredTest>>, findEligibleTests, (const wstring &), (override));
    MOCK_METHOD(bool, isEmpty, (), (override));
    MOCK_METHOD(long, count, (), (override));
};
}

// AC21-10: creation must not persist; persistence failure must reach the caller.
TEST_F(RegisteredTestServiceFixture, DelegatesSaveAndPropagatesRepositoryFailure) {
    auto mock = make_shared<::testing::StrictMock<RegisteredTestRepositoryMock>>();
    RegisteredTestService mockedService(factory.getClientRepository(),
        factory.getClinicalAnalysisLaboratoryRepository(), factory.getTestTypeRepository(), mock, barcodeGenerator);
    EXPECT_CALL(*mock, getById(::testing::A<shared_ptr<RegisteredTestId>>())).WillOnce(::testing::Return(nullopt));
    EXPECT_CALL(*mock, save(::testing::_)).Times(0);
    auto test = mockedService.create(validDto());
    ASSERT_NE(test, nullptr);
    ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(mock.get()));
    EXPECT_CALL(*mock, save(test)).WillOnce(::testing::Return(Result::NOK(L"Persistence failed.")));
    const auto result = mockedService.save(test);
    EXPECT_TRUE(result.isNOK());
    EXPECT_EQ(result.getMessage(), L"Persistence failed.");
}
