#include <memory>
#include <optional>
#include "gtest/gtest.h"
#include "domain/model/Client.h"
#include "infrastructure/memory/MemoryClientRepository.h"

class MemoryClientRepositoryFixture : public ::testing::Test {
protected:
    unique_ptr<MemoryClientRepository> repo;
    shared_ptr<Client> client1;
    shared_ptr<Client> client2;

    void SetUp() override {
        repo = make_unique<MemoryClientRepository>();
        client1 = make_shared<Client>(
                L"Alice Johnson", L"12345678", L"1234567890", L"1995-06-15",
                L"Female", L"987654321", L"447911123456", L"alice@uklabs.co.uk"
        );
        client2 = make_shared<Client>(
                L"Bob Smith", L"87654321", L"0987654321", L"1988-03-22",
                L"", L"123456789", L"447922222222", L"bob@uklabs.co.uk"
        );
    }
};

TEST_F(MemoryClientRepositoryFixture, StartsEmptyAndSavesValidClient) {
    EXPECT_TRUE(repo->isEmpty());
    EXPECT_EQ(repo->count(), 0);

    EXPECT_TRUE(repo->save(client1).isOK());
    EXPECT_FALSE(repo->isEmpty());
    EXPECT_EQ(repo->count(), 1);
}

TEST_F(MemoryClientRepositoryFixture, RejectsSavingNullClient) {
    EXPECT_TRUE(repo->save(nullptr).isNOK());
    EXPECT_TRUE(repo->isEmpty());
}

TEST_F(MemoryClientRepositoryFixture, RejectsDuplicateCitizenCardNumber) {
    ASSERT_TRUE(repo->save(client1).isOK());

    shared_ptr<Client> duplicateCc = make_shared<Client>(
            L"Duplicate CC", L"12345678", L"1111111111", L"1990-01-01",
            L"Male", L"111111111", L"447933333333", L"dupcc@uklabs.co.uk"
    );
    EXPECT_TRUE(repo->save(duplicateCc).isNOK());
    EXPECT_EQ(repo->count(), 1);
}

TEST_F(MemoryClientRepositoryFixture, RejectsDuplicateNhsNumber) {
    ASSERT_TRUE(repo->save(client1).isOK());

    shared_ptr<Client> duplicateNhs = make_shared<Client>(
            L"Duplicate NHS", L"22222222", L"1234567890", L"1990-01-01",
            L"Male", L"222222222", L"447933333333", L"dupnhs@uklabs.co.uk"
    );
    EXPECT_TRUE(repo->save(duplicateNhs).isNOK());
    EXPECT_EQ(repo->count(), 1);
}

TEST_F(MemoryClientRepositoryFixture, RejectsDuplicateTaxIdentificationNumber) {
    ASSERT_TRUE(repo->save(client1).isOK());

    shared_ptr<Client> duplicateTif = make_shared<Client>(
            L"Duplicate TIF", L"33333333", L"3333333333", L"1990-01-01",
            L"Male", L"987654321", L"447933333333", L"duptif@uklabs.co.uk"
    );
    EXPECT_TRUE(repo->save(duplicateTif).isNOK());
    EXPECT_EQ(repo->count(), 1);
}

TEST_F(MemoryClientRepositoryFixture, SavingSameStoredClientInstanceSucceedsWithoutDuplicating) {
    ASSERT_TRUE(repo->save(client1).isOK());
    EXPECT_TRUE(repo->save(client1).isOK());
    EXPECT_EQ(repo->count(), 1);

    optional<shared_ptr<Client>> found = repo->getById(L"12345678");
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found.value()->getName(), L"Alice Johnson");
}

TEST_F(MemoryClientRepositoryFixture, FindsByCitizenCardNhsAndTif) {
    ASSERT_TRUE(repo->save(client1).isOK());
    ASSERT_TRUE(repo->save(client2).isOK());

    EXPECT_TRUE(repo->getById(L"12345678").has_value());
    EXPECT_TRUE(repo->getById(make_shared<ClientId>(L"87654321")).has_value());
    EXPECT_FALSE(repo->getById(L"99999999").has_value());

    EXPECT_TRUE(repo->getByNhsNumber(L"1234567890").has_value());
    EXPECT_FALSE(repo->getByNhsNumber(L"5555555555").has_value());

    EXPECT_TRUE(repo->getByTaxIdentificationNumber(L"987654321").has_value());
    EXPECT_FALSE(repo->getByTaxIdentificationNumber(L"555555555").has_value());

    EXPECT_EQ(repo->getAll().size(), 2u);
}

TEST_F(MemoryClientRepositoryFixture, RemovesExistingAndRejectsMissingOrNull) {
    ASSERT_TRUE(repo->save(client1).isOK());
    EXPECT_TRUE(repo->remove(nullptr).isNOK());
    EXPECT_TRUE(repo->remove(client2).isNOK());
    EXPECT_TRUE(repo->remove(client1).isOK());
    EXPECT_TRUE(repo->isEmpty());
}
