#include "gtest/gtest.h"
#include "domain/model/RegisteredTest.h"

// AC40-7, AC40-8, AC40-11, AC40-13: the aggregate protects its own invariant.
TEST(RegisteredTestSamplesTests, CreatesAllSamplesOrLeavesOriginalCollectionUnchanged) {
    auto client = make_shared<Client>(L"John Doe", L"12345678", L"1234567890",
        L"1992-04-10", L"Male", L"987654321", L"447700900001", L"john@example.com");
    auto lab = make_shared<ClinicalAnalysisLaboratory>(L"LAB01", L"London",
        L"02079460901", L"lab01@example.com", L"08:00", L"18:00");
    auto parameter = make_shared<TestTypeParameter>(make_shared<Parameter>(L"COV01",
        L"SARS-CoV-2", L"Virus detection", L"Positive/Negative", MetricType::Qualitative));
    auto type = make_shared<TestType>(L"0001", L"NH001", L"Swab collection",
        list<shared_ptr<TestTypeParameter>>{parameter});
    RegisteredTest test(L"RT-1", client, lab, type, {parameter}, L"2026-12-17", L"2026-12-18");

    EXPECT_TRUE(test.recordSamples({}, L"MLT01").isNOK());
    EXPECT_TRUE(test.recordSamples({L"ABC-1", L"ABC-1"}, L"MLT01").isNOK());
    EXPECT_TRUE(test.recordSamples({L"ABC-1", L"   "}, L"MLT01").isNOK());
    EXPECT_TRUE(test.recordSamples({L"ABC-1"}, L" ").isNOK());
    ASSERT_TRUE(test.getSamples().empty());

    ASSERT_TRUE(test.recordSamples({L"ABC-1", L"ABC-2"}, L"MLT01").isOK());
    ASSERT_EQ(test.getSamples().size(), 2u);
    EXPECT_EQ(test.getSampleBarcodes(), (list<wstring>{L"ABC-1", L"ABC-2"}));
    for (const auto &sample : test.getSamples()) {
        EXPECT_EQ(sample.getEmployeeId(), L"MLT01");
    }
    EXPECT_TRUE(test.recordSamples({L"ABC-3"}, L"MLT01").isNOK());
    EXPECT_EQ(test.getSampleBarcodes(), (list<wstring>{L"ABC-1", L"ABC-2"}));
}
