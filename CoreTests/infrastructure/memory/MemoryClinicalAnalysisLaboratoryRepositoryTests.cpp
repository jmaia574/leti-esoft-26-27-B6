#include <memory>
#include <optional>
#include "gtest/gtest.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/repositories/RepositoryFactory.h"
#include "infrastructure/memory/MemoryClinicalAnalysisLaboratoryRepository.h"
#include "infrastructure/memory/MemoryRepositoryFactory.h"

class MemoryClinicalAnalysisLaboratoryRepositoryFixture : public ::testing::Test {
protected:
    unique_ptr<MemoryClinicalAnalysisLaboratoryRepository> repo;
    shared_ptr<ClinicalAnalysisLaboratory> lab1;
    shared_ptr<ClinicalAnalysisLaboratory> lab2;

    void SetUp() override {
        repo = make_unique<MemoryClinicalAnalysisLaboratoryRepository>();
        lab1 = make_shared<ClinicalAnalysisLaboratory>(
                L"ab123", L"123 Oxford Street", L"02079460123", L"info@londonlab.co.uk", L"08:00", L"18:00"
        );
        lab2 = make_shared<ClinicalAnalysisLaboratory>(
                L"MAN02", L"45 Market Street", L"01618200222", L"manchester@uklabs.co.uk", L"09:00", L"17:30"
        );
    }
};

TEST_F(MemoryClinicalAnalysisLaboratoryRepositoryFixture, StartsEmptyAndSavesValidLaboratory) {
    EXPECT_TRUE(repo->isEmpty());
    EXPECT_EQ(repo->count(), 0);

    EXPECT_TRUE(repo->save(lab1).isOK());
    EXPECT_FALSE(repo->isEmpty());
    EXPECT_EQ(repo->count(), 1);
}

TEST_F(MemoryClinicalAnalysisLaboratoryRepositoryFixture, RejectsSavingNullLaboratory) {
    EXPECT_TRUE(repo->save(nullptr).isNOK());
    EXPECT_TRUE(repo->isEmpty());
}

TEST_F(MemoryClinicalAnalysisLaboratoryRepositoryFixture, RejectsDuplicateCodeIgnoringCase) {
    ASSERT_TRUE(repo->save(lab1).isOK());

    shared_ptr<ClinicalAnalysisLaboratory> dupCode = make_shared<ClinicalAnalysisLaboratory>(
            L"AB123", L"789 New Street", L"02079469999", L"other@uklabs.co.uk", L"09:00", L"17:00"
    );
    EXPECT_TRUE(repo->save(dupCode).isNOK());
    EXPECT_EQ(repo->count(), 1);
}

TEST_F(MemoryClinicalAnalysisLaboratoryRepositoryFixture, SavingSameStoredInstanceSucceedsWithoutDuplicating) {
    ASSERT_TRUE(repo->save(lab1).isOK());
    EXPECT_TRUE(repo->save(lab1).isOK());
    EXPECT_EQ(repo->count(), 1);

    optional<shared_ptr<ClinicalAnalysisLaboratory>> found = repo->getById(L"AB123");
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found.value()->getCode(), L"ab123");
}

TEST_F(MemoryClinicalAnalysisLaboratoryRepositoryFixture, FindsByCodePhoneEmailAndGetsAll) {
    ASSERT_TRUE(repo->save(lab1).isOK());
    ASSERT_TRUE(repo->save(lab2).isOK());

    EXPECT_TRUE(repo->getById(L"AB123").has_value());
    EXPECT_TRUE(repo->getById(make_shared<ClinicalAnalysisLaboratoryId>(L"man02")).has_value());
    EXPECT_FALSE(repo->getById(L"ZZZZZ").has_value());

    EXPECT_TRUE(repo->getByPhoneNumber(L"02079460123").has_value());
    EXPECT_FALSE(repo->getByPhoneNumber(L"999999").has_value());

    EXPECT_TRUE(repo->getByEmail(L"MANCHESTER@UKLABS.CO.UK").has_value());
    EXPECT_FALSE(repo->getByEmail(L"missing@uklabs.co.uk").has_value());

    EXPECT_EQ(repo->getAll().size(), 2u);
}

TEST_F(MemoryClinicalAnalysisLaboratoryRepositoryFixture, RemovesExistingAndRejectsMissingOrNull) {
    ASSERT_TRUE(repo->save(lab1).isOK());

    EXPECT_TRUE(repo->remove(nullptr).isNOK());
    EXPECT_TRUE(repo->remove(lab2).isNOK());
    EXPECT_TRUE(repo->remove(lab1).isOK());
    EXPECT_TRUE(repo->isEmpty());
}

TEST_F(MemoryClinicalAnalysisLaboratoryRepositoryFixture, MemoryRepositoryFactoryProvidesSharedLaboratoryRepository) {
    shared_ptr<RepositoryFactory> factory = make_shared<MemoryRepositoryFactory>();
    shared_ptr<ClinicalAnalysisLaboratoryRepository> repo1 = factory->getClinicalAnalysisLaboratoryRepository();
    shared_ptr<ClinicalAnalysisLaboratoryRepository> repo2 = factory->getClinicalAnalysisLaboratoryRepository();

    ASSERT_NE(repo1, nullptr);
    ASSERT_NE(repo2, nullptr);
    EXPECT_EQ(repo1, repo2);

    ASSERT_TRUE(repo1->save(lab1).isOK());
    const optional<shared_ptr<ClinicalAnalysisLaboratory>> found = repo2->getById(L"AB123");
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found.value(), lab1);
}
