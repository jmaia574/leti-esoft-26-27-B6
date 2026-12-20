#include <list>
#include <memory>
#include <optional>
#include "gtest/gtest.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/TestTypeParameter.h"
#include "domain/parameter/Parameter.h"
#include "domain/testType/TestType.h"
#include "infrastructure/memory/MemoryRegisteredTestRepository.h"

class MemoryRegisteredTestRepositoryUS50Fixture : public ::testing::Test {
protected:
    unique_ptr<MemoryRegisteredTestRepository> repo;
    shared_ptr<Parameter> rbcParam;
    shared_ptr<RegisteredTest> bloodTest;
    shared_ptr<RegisteredTest> covidTest;

    void SetUp() override {
        repo = make_unique<MemoryRegisteredTestRepository>();
        auto client = make_shared<Client>(
            L"Alice Johnson", L"12345678", L"1234567890", L"1995-06-15",
            L"Female", L"987654321", L"447911123456", L"alice@uklabs.co.uk"
        );
        auto lab = make_shared<ClinicalAnalysisLaboratory>(
            L"LAB01", L"123 Oxford Street", L"02079460123",
            L"london@uklabs.co.uk", L"08:00", L"18:00"
        );
        rbcParam = make_shared<Parameter>(
            L"RBC01", L"Red Blood Cells", L"Erythrocyte count", L"10^12/L",
            MetricType::Numeric, 4.2, 5.4
        );
        auto covidParam = make_shared<Parameter>(
            L"COV01", L"SARS-CoV-2", L"Virus detection", L"Positive/Negative",
            MetricType::Qualitative
        );
        auto rbcAssoc = make_shared<TestTypeParameter>(rbcParam);
        auto covidAssoc = make_shared<TestTypeParameter>(covidParam);
        auto bloodType = make_shared<TestType>(L"0001", L"NH001", L"Blood collection", list<shared_ptr<TestTypeParameter>>{rbcAssoc});
        auto covidType = make_shared<TestType>(L"0002", L"NH002", L"Swab collection", list<shared_ptr<TestTypeParameter>>{covidAssoc});

        bloodTest = make_shared<RegisteredTest>(
            L"RT-101", client, lab, bloodType,
            list<shared_ptr<TestTypeParameter>>{rbcAssoc}, L"2026-11-10", L"2026-11-12"
        );
        bloodTest->recordSamples({L"SMP-BLOOD-1", L"SMP-BLOOD-2"}, L"MLT01");

        covidTest = make_shared<RegisteredTest>(
            L"RT-102", client, lab, covidType,
            list<shared_ptr<TestTypeParameter>>{covidAssoc}, L"2026-11-11", L"2026-11-12"
        );
        covidTest->recordSamples({L"SMP-COVID-1"}, L"MLT01");
    }
};

TEST_F(MemoryRegisteredTestRepositoryUS50Fixture, FindsTestByAnySampleBarcodeOfMultiSampleTest) {
    ASSERT_TRUE(repo->save(bloodTest).isOK());
    ASSERT_TRUE(repo->save(covidTest).isOK());

    auto byFirst = repo->getBySampleBarcode(L"SMP-BLOOD-1");
    auto bySecond = repo->getBySampleBarcode(L"  SMP-BLOOD-2  ");
    auto byCovid = repo->getBySampleBarcode(L"SMP-COVID-1");

    ASSERT_TRUE(byFirst.has_value());
    ASSERT_TRUE(bySecond.has_value());
    ASSERT_TRUE(byCovid.has_value());
    EXPECT_EQ(byFirst.value()->getTestId(), L"RT-101");
    EXPECT_EQ(bySecond.value()->getTestId(), L"RT-101");
    EXPECT_EQ(byCovid.value()->getTestId(), L"RT-102");
}

TEST_F(MemoryRegisteredTestRepositoryUS50Fixture, ReturnsEmptyForBlankOrUnknownSampleBarcode) {
    ASSERT_TRUE(repo->save(bloodTest).isOK());
    EXPECT_FALSE(repo->getBySampleBarcode(L"").has_value());
    EXPECT_FALSE(repo->getBySampleBarcode(L"   ").has_value());
    EXPECT_FALSE(repo->getBySampleBarcode(L"SMP-UNKNOWN").has_value());
}

TEST_F(MemoryRegisteredTestRepositoryUS50Fixture, InPlaceUpdateAfterRecordingResultsReflectsInPendingDiagnosis) {
    ASSERT_TRUE(repo->save(bloodTest).isOK());
    EXPECT_TRUE(repo->getPendingDiagnosis().empty());

    ASSERT_TRUE(bloodTest->recordParameterResults({
        ParameterResult(rbcParam, L"4.9", L"2026-11-12 10:15")
    }).isOK());
    EXPECT_TRUE(repo->save(bloodTest).isOK());
    EXPECT_EQ(repo->count(), 1);
    EXPECT_EQ(repo->getPendingDiagnosis().size(), 1u);
}
