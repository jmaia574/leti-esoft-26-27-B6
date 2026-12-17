#include <list>
#include <memory>
#include <stdexcept>
#include "gtest/gtest.h"
#include "domain/dto/ClientDTO.h"
#include "domain/mappers/ClientMapper.h"
#include "domain/model/Client.h"

class ClientUpdateFixture : public ::testing::Test {
protected:
    shared_ptr<Client> client;

    void SetUp() override {
        client = make_shared<Client>(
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

    void expectOriginalStateUnchanged() const {
        EXPECT_EQ(client->getName(), L"Alice Johnson");
        EXPECT_EQ(client->getCitizenCardNumber(), L"12345678");
        EXPECT_EQ(client->getNhsNumber(), L"1234567890");
        EXPECT_EQ(client->getBirthDate(), L"1995-06-15");
        EXPECT_EQ(client->getSex(), L"Female");
        EXPECT_EQ(client->getTaxIdentificationNumber(), L"987654321");
        EXPECT_EQ(client->getPhoneNumber(), L"447911123456");
        EXPECT_EQ(client->getEmail(), L"alice.johnson@uklabs.co.uk");
    }
};

TEST_F(ClientUpdateFixture, UpdatesEditablePersonalDataAndPreservesOfficialIdentifiers) {
    const Result result = client->updatePersonalData(
        L"  Alice Smith  ",
        L"1996-02-29",
        L"  other  ",
        L"  447900000111  ",
        L"  alice.smith@uklabs.co.uk  "
    );

    EXPECT_TRUE(result.isOK());
    EXPECT_EQ(client->getName(), L"Alice Smith");
    EXPECT_EQ(client->getBirthDate(), L"1996-02-29");
    EXPECT_EQ(client->getSex(), L"Other");
    EXPECT_EQ(client->getPhoneNumber(), L"447900000111");
    EXPECT_EQ(client->getEmail(), L"alice.smith@uklabs.co.uk");

    // Official identifiers remain read-only
    EXPECT_EQ(client->getCitizenCardNumber(), L"12345678");
    EXPECT_EQ(client->getNhsNumber(), L"1234567890");
    EXPECT_EQ(client->getTaxIdentificationNumber(), L"987654321");
}

TEST_F(ClientUpdateFixture, AllowsClearingOptionalSexField) {
    EXPECT_TRUE(client->updatePersonalData(
        L"Alice Johnson", L"1995-06-15", L"", L"447911123456", L"alice.johnson@uklabs.co.uk"
    ).isOK());
    EXPECT_EQ(client->getSex(), L"");
}

TEST_F(ClientUpdateFixture, RejectsInvalidEditableFieldsWithoutPartialMutation) {
    // Invalid name (empty / whitespace)
    EXPECT_TRUE(client->updatePersonalData(L"   ", L"1990-01-01", L"Male", L"447999999999", L"new@uklabs.co.uk").isNOK());
    expectOriginalStateUnchanged();

    // Invalid birth date (non-leap Feb 29 and future date)
    EXPECT_TRUE(client->updatePersonalData(L"New Name", L"2023-02-29", L"Male", L"447999999999", L"new@uklabs.co.uk").isNOK());
    EXPECT_TRUE(client->updatePersonalData(L"New Name", L"2999-01-01", L"Male", L"447999999999", L"new@uklabs.co.uk").isNOK());
    expectOriginalStateUnchanged();

    // Invalid sex
    EXPECT_TRUE(client->updatePersonalData(L"New Name", L"1990-01-01", L"Unknown", L"447999999999", L"new@uklabs.co.uk").isNOK());
    expectOriginalStateUnchanged();

    // Invalid phone number
    EXPECT_TRUE(client->updatePersonalData(L"New Name", L"1990-01-01", L"Male", L"12345", L"new@uklabs.co.uk").isNOK());
    expectOriginalStateUnchanged();

    // Invalid email after valid preceding changes: must not partially mutate entity
    EXPECT_TRUE(client->updatePersonalData(L"Updated Name", L"1991-03-20", L"Male", L"447999888777", L"invalid-email").isNOK());
    expectOriginalStateUnchanged();
}

TEST_F(ClientUpdateFixture, MapperConvertsToDTOAndAppliesOnlyEditableFields) {
    const ClientDTO dto = ClientMapper::toDTO(client);
    EXPECT_EQ(dto.name, L"Alice Johnson");
    EXPECT_EQ(dto.citizenCardNumber, L"12345678");
    EXPECT_EQ(dto.nhsNumber, L"1234567890");
    EXPECT_EQ(dto.taxIdentificationNumber, L"987654321");

    const ClientDTO tamperedDto(
        L"Alice Brown",
        L"99999999",
        L"9999999999",
        L"1994-11-10",
        L"female",
        L"111111111",
        L"447922233344",
        L"alice.brown@uklabs.co.uk"
    );

    EXPECT_TRUE(ClientMapper::updateModel(client, tamperedDto).isOK());
    EXPECT_EQ(client->getName(), L"Alice Brown");
    EXPECT_EQ(client->getEmail(), L"alice.brown@uklabs.co.uk");

    // Official identifiers strictly preserved
    EXPECT_EQ(client->getCitizenCardNumber(), L"12345678");
    EXPECT_EQ(client->getNhsNumber(), L"1234567890");
    EXPECT_EQ(client->getTaxIdentificationNumber(), L"987654321");
}

TEST_F(ClientUpdateFixture, MapperHandlesNullClientSafely) {
    EXPECT_THROW(ClientMapper::toDTO(shared_ptr<Client>(nullptr)), invalid_argument);
    EXPECT_TRUE(ClientMapper::updateModel(nullptr, ClientMapper::toDTO(client)).isNOK());
}