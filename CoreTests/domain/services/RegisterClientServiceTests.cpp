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
    ClientDTO createValidDto() {
        return ClientDTO(
                L"Alice Johnson",
                L"12345678",
                L"1234567890",
                L"1995-06-15",
                L"Female",
                L"987654321",
                L"447911123456",
                L"alice@uklabs.co.uk"
        );
    }
};

TEST_F(RegisterClientServiceFixture, CreateWithValidDTO) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    shared_ptr<Client> client = service.create(createValidDto());
    ASSERT_NE(client, nullptr);
    EXPECT_EQ(client->getCitizenCardNumber(), L"12345678");
}

TEST_F(RegisterClientServiceFixture, CreateWithInvalidDTOThrows) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    ClientDTO invalidDto = createValidDto();
    invalidDto.nhsNumber = L"123";
    EXPECT_THROW(service.create(invalidDto), invalid_argument);
}

TEST_F(RegisterClientServiceFixture, AddOrUpdateWithUniqueClientSucceeds) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    shared_ptr<Client> client = service.create(createValidDto());

    EXPECT_CALL(*repo, getById(wstring(L"12345678"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByNhsNumber(wstring(L"1234567890"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByTaxIdentificationNumber(wstring(L"987654321"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, save(client)).Times(1).WillOnce(Return(Result::OK()));

    EXPECT_TRUE(service.addOrUpdate(client).isOK());
}

TEST_F(RegisterClientServiceFixture, AddOrUpdateRejectsDuplicateCitizenCardNumber) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    shared_ptr<Client> existing = service.create(createValidDto());
    shared_ptr<Client> candidate = service.create(createValidDto());

    EXPECT_CALL(*repo, getById(wstring(L"12345678"))).Times(1).WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(_)).Times(0);

    EXPECT_TRUE(service.addOrUpdate(candidate).isNOK());
}

TEST_F(RegisterClientServiceFixture, AddOrUpdateRejectsDuplicateNhsNumber) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    shared_ptr<Client> existing = service.create(createValidDto());
    ClientDTO dto = createValidDto();
    dto.citizenCardNumber = L"87654321";
    shared_ptr<Client> candidate = service.create(dto);

    EXPECT_CALL(*repo, getById(wstring(L"87654321"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByNhsNumber(wstring(L"1234567890"))).Times(1).WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(_)).Times(0);

    EXPECT_TRUE(service.addOrUpdate(candidate).isNOK());
}

TEST_F(RegisterClientServiceFixture, AddOrUpdateRejectsDuplicateTIF) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    shared_ptr<Client> existing = service.create(createValidDto());
    ClientDTO dto = createValidDto();
    dto.citizenCardNumber = L"87654321";
    dto.nhsNumber = L"0987654321";
    shared_ptr<Client> candidate = service.create(dto);

    EXPECT_CALL(*repo, getById(wstring(L"87654321"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByNhsNumber(wstring(L"0987654321"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByTaxIdentificationNumber(wstring(L"987654321"))).Times(1).WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(_)).Times(0);

    EXPECT_TRUE(service.addOrUpdate(candidate).isNOK());
}

TEST_F(RegisterClientServiceFixture, AddOrUpdatePropagatesRepositoryError) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    shared_ptr<Client> client = service.create(createValidDto());

    EXPECT_CALL(*repo, getById(wstring(L"12345678"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByNhsNumber(wstring(L"1234567890"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByTaxIdentificationNumber(wstring(L"987654321"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, save(client)).Times(1).WillOnce(Return(Result::NOK(L"DB error")));

    EXPECT_TRUE(service.addOrUpdate(client).isNOK());
}

TEST_F(RegisterClientServiceFixture, AddOrUpdateRejectsNullClient) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);

    EXPECT_CALL(*repo, save(_)).Times(0);
    EXPECT_TRUE(service.addOrUpdate(nullptr).isNOK());
}
