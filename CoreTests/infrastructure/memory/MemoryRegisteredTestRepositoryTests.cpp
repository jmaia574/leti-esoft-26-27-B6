#include <list>
#include <memory>
#include <optional>
#include "gtest/gtest.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Sample.h"
#include "domain/parameter/Parameter.h"
#include "domain/testType/TestType.h"
#include "infrastructure/memory/MemoryRegisteredTestRepository.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"

class MemoryRegisteredTestRepositoryFixture : public ::testing::Test {
protected:
    unique_ptr<MemoryRegisteredTestRepository> repo;
    shared_ptr<Client> client;
    shared_ptr<ClinicalAnalysisLaboratory> lab;
    shared_ptr<TestType> bloodType;
    shared_ptr<TestType> covidType;
    shared_ptr<Parameter> rbcParam;
    shared_ptr<Parameter> covidParam;
    shared_ptr<RegisteredTest> bloodTest;
    shared_ptr<RegisteredTest> covidTest;

    void SetUp() override {
        repo = make_unique<MemoryRegisteredTestRepository>();
        client = make_shared<Client>(
            L"Alice Johnson", L"12345678", L"1234567890", L"1995-06-15",
            L"Female", L"987654321", L"447911123456", L"alice@uklabs.co.uk"
        );
        lab = make_shared<ClinicalAnalysisLaboratory>(
            L"LAB01", L"123 Oxford Street", L"02079460123",
            L"london@uklabs.co.uk", L"08:00", L"18:00"
        );
        bloodType = make_shared<TestType>(L"1001", L"NHS01", L"Venous blood draw");
        covidType = make_shared<TestType>(L"2001", L"NHS02", L"Nasopharyngeal swab");
        rbcParam = make_shared<Parameter>(
            L"RBC01", L"Red Blood Cells", L"Erythrocyte count", L"10^12/L",
            MetricType::Numeric, 4.2, 5.4
        );
        covidParam = make_shared<Parameter>(
            L"COV19", L"COVID-19", L"SARS-CoV-2 assay", L"Qualitative",
            MetricType::Qualitative
        );

        bloodTest = make_shared<RegisteredTest>(
            L"TST-001", client, lab, bloodType,
            list<shared_ptr<Parameter>>{rbcParam}, L"2026-11-10", L"2026-11-12"
        );
        bloodTest->addSample(make_shared<Sample>(L"SMP-BLOOD-1"));
        bloodTest->addSample(make_shared<Sample>(L"SMP-BLOOD-2"));

        covidTest = make_shared<RegisteredTest>(
            L"TST-002", client, lab, covidType,
            list<shared_ptr<Parameter>>{covidParam}, L"2026-11-11", L"2026-11-12"
        );
        covidTest->addSample(make_shared<Sample>(L"SMP-COVID-1"));
    }
};

TEST_F(MemoryRegisteredTestRepositoryFixture, SavesUpdatesInPlaceAndRejectsNullOrDuplicates) {
    EXPECT_TRUE(repo->isEmpty());
    EXPECT_TRUE(repo->save(nullptr).isNOK());
    ASSERT_TRUE(repo->save(bloodTest).isOK());

    // Idempotent in-place update after recording results
    ASSERT_TRUE(bloodTest->recordParameterResults({
        make_shared<ParameterResult>(rbcParam, L"4.9", L"2026-11-12 10:15")
    }).isOK());
    EXPECT_TRUE(repo->save(bloodTest).isOK());

    // Duplicate test ID and duplicate sample barcode across tests rejected
    auto dupId = make_shared<RegisteredTest>(L"TST-001", client, lab, covidType, list<shared_ptr<Parameter>>{covidParam}, L"2026-11-10", L"2026-11-12");
    auto dupBarcode = make_shared<RegisteredTest>(L"TST-999", client, lab, covidType, list<shared_ptr<Parameter>>{covidParam}, L"2026-11-10", L"2026-11-12");
    dupBarcode->addSample(make_shared<Sample>(L"SMP-BLOOD-2"));

    EXPECT_TRUE(repo->save(dupId).isNOK());
    EXPECT_TRUE(repo->save(dupBarcode).isNOK());
    EXPECT_EQ(repo->count(), 1);
}

TEST_F(MemoryRegisteredTestRepositoryFixture, FindsTestByAnySampleBarcodeAndHandlesMissingQueries) {
    ASSERT_TRUE(repo->save(bloodTest).isOK());
    ASSERT_TRUE(repo->save(covidTest).isOK());

    ASSERT_TRUE(repo->getBySampleBarcode(L"SMP-BLOOD-1").has_value());
    ASSERT_TRUE(repo->getBySampleBarcode(L"  SMP-BLOOD-2  ").has_value());
    EXPECT_EQ(repo->getBySampleBarcode(L"SMP-BLOOD-2").value()->getTestId(), L"TST-001");
    EXPECT_TRUE(repo->getBySampleBarcode(L"SMP-COVID-1").has_value());
    EXPECT_TRUE(repo->getById(L"TST-001").has_value());

    EXPECT_FALSE(repo->getBySampleBarcode(L"   ").has_value());
    EXPECT_FALSE(repo->getBySampleBarcode(L"SMP-UNKNOWN").has_value());
    EXPECT_FALSE(repo->getById(L"INVALID ID!").has_value());
}

TEST_F(MemoryRegisteredTestRepositoryFixture, RemovesStoredTestAndRejectsMissingOrNull) {
    ASSERT_TRUE(repo->save(bloodTest).isOK());
    EXPECT_TRUE(repo->remove(nullptr).isNOK());
    EXPECT_TRUE(repo->remove(covidTest).isNOK());
    EXPECT_TRUE(repo->remove(bloodTest).isOK());
    EXPECT_TRUE(repo->isEmpty());
}

TEST_F(MemoryRegisteredTestRepositoryFixture, FactoryProvidesSharedRepositoryInstance) {
    MemoryRepositoryFactory factory;
    auto repo1 = factory.getRegisteredTestRepository();
    auto repo2 = factory.getRegisteredTestRepository();
    ASSERT_NE(repo1, nullptr);
    EXPECT_EQ(repo1, repo2);

    ASSERT_TRUE(repo1->save(bloodTest).isOK());
    EXPECT_EQ(repo2->getAll().size(), 1u);
}
