#include <memory>
#include <optional>
#include <stdexcept>
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "domain/dto/ClientDTO.h"
#include "domain/model/Client.h"
#include "domain/services/ClientService.h"
#include "../repositories/ClientRepositoryMock.h"

using ::testing::_;
using ::testing::Return;
using ::testing::Throw;

class UpdateClientDataServiceFixture : public ::testing::Test {
protected:
    shared_ptr<Client> createExistingClient() {
        return make_shared<Client>(
            L"Alice Johnson",
            L"12345678",
            L"1234567890",
            L"1995-06-15",
            L"Female",
            L"987654321",
            L"447911123456",
            L"alice.johnson@uklabs.co.uk"
        );
    }

    ClientDTO createUpdatedDto() {
        return ClientDTO(
            L"Alice Smith",
            L"12345678",
            L"1234567890",
            L"1994-05-10",
            L"Other",
            L"987654321",
            L"447900112233",
            L"alice.smith@uklabs.co.uk"
        );
    }
};

TEST_F(UpdateClientDataServiceFixture, GetPersonalDataReturnsDTOOrEmptyWhenNotFound) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);
    shared_ptr<Client> existing = createExistingClient();

    EXPECT_CALL(*repo, getById(wstring(L"12345678")))
        .Times(1)
        .WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, getById(wstring(L"99999999")))
        .Times(1)
        .WillOnce(Return(nullopt));

    const optional<ClientDTO> found = service.getPersonalData(L"12345678");
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, L"Alice Johnson");
    EXPECT_EQ(found->citizenCardNumber, L"12345678");

    EXPECT_FALSE(service.getPersonalData(L"99999999").has_value());
}

TEST_F(UpdateClientDataServiceFixture, UpdatePersonalDataSucceedsAndPersistsClient) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);
    shared_ptr<Client> existing = createExistingClient();

    EXPECT_CALL(*repo, getById(wstring(L"12345678")))
        .Times(1)
        .WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(existing))
        .Times(1)
        .WillOnce(Return(Result::OK()));

    EXPECT_TRUE(service.updatePersonalData(L"12345678", createUpdatedDto()).isOK());
    EXPECT_EQ(existing->getName(), L"Alice Smith");
    EXPECT_EQ(existing->getEmail(), L"alice.smith@uklabs.co.uk");
}

TEST_F(UpdateClientDataServiceFixture, RejectsUnknownClientAndInvalidDataWithoutSaving) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);
    shared_ptr<Client> existing = createExistingClient();

    EXPECT_CALL(*repo, getById(wstring(L"99999999")))
        .Times(1)
        .WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getById(wstring(L"12345678")))
        .Times(1)
        .WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(_)).Times(0);

    // Unknown client
    EXPECT_TRUE(service.updatePersonalData(L"99999999", createUpdatedDto()).isNOK());

    // Invalid personal data (entity rejects before persistence)
    ClientDTO invalidDto = createUpdatedDto();
    invalidDto.email = L"invalid-email";
    EXPECT_TRUE(service.updatePersonalData(L"12345678", invalidDto).isNOK());
    EXPECT_EQ(existing->getName(), L"Alice Johnson");
    EXPECT_EQ(existing->getEmail(), L"alice.johnson@uklabs.co.uk");
}

TEST_F(UpdateClientDataServiceFixture, PreservesOfficialIdentifiersWhenDtoContainsDifferentValues) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);
    shared_ptr<Client> existing = createExistingClient();

    ClientDTO tamperedDto = createUpdatedDto();
    tamperedDto.citizenCardNumber = L"87654321";
    tamperedDto.nhsNumber = L"0987654321";
    tamperedDto.taxIdentificationNumber = L"123456789";

    EXPECT_CALL(*repo, getById(wstring(L"12345678")))
        .Times(1)
        .WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(existing))
        .Times(1)
        .WillOnce(Return(Result::OK()));

    EXPECT_TRUE(service.updatePersonalData(L"12345678", tamperedDto).isOK());
    EXPECT_EQ(existing->getCitizenCardNumber(), L"12345678");
    EXPECT_EQ(existing->getNhsNumber(), L"1234567890");
    EXPECT_EQ(existing->getTaxIdentificationNumber(), L"987654321");
}

TEST_F(UpdateClientDataServiceFixture, RollsBackOriginalValuesWhenPersistenceFailsOrThrows) {
    shared_ptr<ClientRepositoryMock> repo = make_shared<ClientRepositoryMock>();
    ClientService service(repo);
    shared_ptr<Client> existing = createExistingClient();

    // Case 1: Repository returns NOK
    EXPECT_CALL(*repo, getById(wstring(L"12345678")))
        .Times(2)
        .WillRepeatedly(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(existing))
        .WillOnce(Return(Result::NOK(L"Database write failure.")))
        .WillOnce(Throw(runtime_error("Connection lost")));

    EXPECT_TRUE(service.updatePersonalData(L"12345678", createUpdatedDto()).isNOK());
    EXPECT_EQ(existing->getName(), L"Alice Johnson");
    EXPECT_EQ(existing->getEmail(), L"alice.johnson@uklabs.co.uk");

    // Case 2: Repository throws exception
    EXPECT_THROW(service.updatePersonalData(L"12345678", createUpdatedDto()), runtime_error);
    EXPECT_EQ(existing->getName(), L"Alice Johnson");
    EXPECT_EQ(existing->getEmail(), L"alice.johnson@uklabs.co.uk");
}