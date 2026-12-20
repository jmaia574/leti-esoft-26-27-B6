#include <memory>
#include <optional>
#include <stdexcept>
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "domain/dto/ClientDTO.h"
#include "domain/services/ClientService.h"
#include "../repositories/ClientRepositoryMock.h"

using ::testing::_;
using ::testing::Return;

class RegisterClientServiceFixture : public ::testing::Test {
protected:
    ClientDTO createValidDto(const wstring &cc = L"12345678",
                             const wstring &nhs = L"1234567890",
                             const wstring &tif = L"987654321") {
        return ClientDTO(
            L"Alice Johnson", cc, nhs, L"1995-06-15",
            L"Female", tif, L"447911123456", L"alice@uklabs.co.uk"
        );
    }
};

TEST_F(RegisterClientServiceFixture, RejectsNullRepositoryAndInvalidOrNullInputs) {
    EXPECT_THROW(ClientService(nullptr), invalid_argument);

    auto repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    ClientDTO invalidDto = createValidDto();
    invalidDto.nhsNumber = L"123";
    EXPECT_THROW(service.create(invalidDto), invalid_argument);

    EXPECT_CALL(*repo, save(_)).Times(0);
    EXPECT_TRUE(service.addOrUpdate(nullptr).isNOK());
}

TEST_F(RegisterClientServiceFixture, PersistsUniqueClientAndAllowsIdempotentReSave) {
    auto repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);
    shared_ptr<Client> client = service.create(createValidDto());

    EXPECT_CALL(*repo, getById(wstring(L"12345678")))
        .WillOnce(Return(nullopt))
        .WillOnce(Return(make_optional(client)));
    EXPECT_CALL(*repo, getByNhsNumber(wstring(L"1234567890")))
        .WillOnce(Return(nullopt))
        .WillOnce(Return(make_optional(client)));
    EXPECT_CALL(*repo, getByTaxIdentificationNumber(wstring(L"987654321")))
        .WillOnce(Return(nullopt))
        .WillOnce(Return(make_optional(client)));
    EXPECT_CALL(*repo, save(client)).Times(2).WillRepeatedly(Return(Result::OK()));

    EXPECT_TRUE(service.addOrUpdate(client).isOK());
    EXPECT_TRUE(service.addOrUpdate(client).isOK());
}

TEST_F(RegisterClientServiceFixture, RejectsDuplicateOfficialIdentifiersWithoutSaving) {
    auto repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    shared_ptr<Client> existing = service.create(createValidDto());
    shared_ptr<Client> dupCc = service.create(createValidDto(L"12345678", L"1111111111", L"111111111"));
    shared_ptr<Client> dupNhs = service.create(createValidDto(L"22222222", L"1234567890", L"222222222"));
    shared_ptr<Client> dupTif = service.create(createValidDto(L"33333333", L"3333333333", L"987654321"));

    EXPECT_CALL(*repo, getById(wstring(L"12345678"))).WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, getById(wstring(L"22222222"))).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByNhsNumber(wstring(L"1234567890"))).WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, getById(wstring(L"33333333"))).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByNhsNumber(wstring(L"3333333333"))).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByTaxIdentificationNumber(wstring(L"987654321"))).WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(_)).Times(0);

    EXPECT_TRUE(service.addOrUpdate(dupCc).isNOK());
    EXPECT_TRUE(service.addOrUpdate(dupNhs).isNOK());
    EXPECT_TRUE(service.addOrUpdate(dupTif).isNOK());
}

TEST_F(RegisterClientServiceFixture, PropagatesRepositorySaveError) {
    auto repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);
    shared_ptr<Client> client = service.create(createValidDto());

    EXPECT_CALL(*repo, getById(wstring(L"12345678"))).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByNhsNumber(wstring(L"1234567890"))).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByTaxIdentificationNumber(wstring(L"987654321"))).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, save(client)).WillOnce(Return(Result::NOK(L"DB error")));

    EXPECT_TRUE(service.addOrUpdate(client).isNOK());
}

TEST_F(RegisterClientServiceFixture, DelegatesQueriesToRepository) {
    auto repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);
    shared_ptr<Client> client = service.create(createValidDto());

    EXPECT_CALL(*repo, getById(wstring(L"12345678"))).WillOnce(Return(make_optional(client)));
    EXPECT_CALL(*repo, getAll()).WillOnce(Return(list<shared_ptr<Client>>{client}));

    ASSERT_TRUE(service.getByCitizenCardNumber(L"12345678").has_value());
    EXPECT_EQ(service.getAll().size(), 1u);
}
