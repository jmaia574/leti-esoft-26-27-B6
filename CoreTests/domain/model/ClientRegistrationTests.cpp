#include <stdexcept>
#include "gtest/gtest.h"
#include "domain/model/Client.h"

class ClientRegistrationFixture : public ::testing::Test {
protected:
    Client createSampleClient(const wstring &sex = L"Male") {
        return Client(
                L"Alice Johnson",
                L"12345678",
                L"1234567890",
                L"1995-06-15",
                sex,
                L"987654321",
                L"447911123456",
                L"alice.johnson@uklabs.co.uk"
        );
    }
};

TEST_F(ClientRegistrationFixture, CreateWithValidDataAndSex) {
    Client client = createSampleClient(L"female");
    EXPECT_EQ(client.getName(), L"Alice Johnson");
    EXPECT_EQ(client.getCitizenCardNumber(), L"12345678");
    EXPECT_EQ(client.getNhsNumber(), L"1234567890");
    EXPECT_EQ(client.getBirthDate(), L"1995-06-15");
    EXPECT_EQ(client.getSex(), L"Female");
    EXPECT_EQ(client.getTaxIdentificationNumber(), L"987654321");
    EXPECT_EQ(client.getPhoneNumber(), L"447911123456");
    EXPECT_EQ(client.getEmail(), L"alice.johnson@uklabs.co.uk");
}

TEST_F(ClientRegistrationFixture, CreateWithEmptyOptionalSex) {
    // AC20-2: Sex field is optional
    Client client = createSampleClient(L"");
    EXPECT_EQ(client.getSex(), L"");

    Client clientWhitespaceSex = createSampleClient(L"   ");
    EXPECT_EQ(clientWhitespaceSex.getSex(), L"");
}

TEST_F(ClientRegistrationFixture, RejectsEmptyOrTooLongName) {
    EXPECT_THROW(Client(L"", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"   ", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(wstring(81, L'A'), L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
}

TEST_F(ClientRegistrationFixture, RejectsInvalidCitizenCardNumber) {
    EXPECT_THROW(Client(L"Alice", L"", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"1234567", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678901234567", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"1234ABCD", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
}

TEST_F(ClientRegistrationFixture, RejectsInvalidNhsNumber) {
    EXPECT_THROW(Client(L"Alice", L"12345678", L"", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"123456789", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"12345678901", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"12345A7890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
}

TEST_F(ClientRegistrationFixture, ValidatesBirthDateFormatCalendarAndRange) {
    EXPECT_TRUE(Client::isValidBirthDate(L"2000-02-29"));
    EXPECT_FALSE(Client::isValidBirthDate(L"2023-02-29"));
    EXPECT_FALSE(Client::isValidBirthDate(L"1995-04-31"));
    EXPECT_FALSE(Client::isValidBirthDate(L"15-06-1995"));
    EXPECT_FALSE(Client::isValidBirthDate(L"2999-01-01"));
    EXPECT_FALSE(Client::isValidBirthDate(L"1800-01-01"));
    EXPECT_FALSE(Client::isValidBirthDate(L""));

    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"2023-02-29", L"", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
}

TEST_F(ClientRegistrationFixture, RejectsInvalidSex) {
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"Unknown", L"987654321", L"447911123456", L"a@b.co"),
                 invalid_argument);
}

TEST_F(ClientRegistrationFixture, RejectsInvalidTaxIdentificationNumber) {
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"12345678", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"12345678901", L"447911123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"12345678A", L"447911123456", L"a@b.co"),
                 invalid_argument);
}

TEST_F(ClientRegistrationFixture, RejectsInvalidPhoneNumber) {
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"12345678", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"1234567890123456", L"a@b.co"),
                 invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"44791112345A", L"a@b.co"),
                 invalid_argument);
}

TEST_F(ClientRegistrationFixture, RejectsInvalidEmail) {
    EXPECT_FALSE(Client::isValidEmail(L""));
    EXPECT_FALSE(Client::isValidEmail(L"plainaddress"));
    EXPECT_FALSE(Client::isValidEmail(L"a@b@c.com"));
    EXPECT_FALSE(Client::isValidEmail(L"user@domain"));
    EXPECT_FALSE(Client::isValidEmail(L"user@domain.c"));
    EXPECT_FALSE(Client::isValidEmail(L"user name@domain.com"));
    EXPECT_FALSE(Client::isValidEmail(L".user@domain.com"));
    EXPECT_FALSE(Client::isValidEmail(L"user@domain..com"));
    EXPECT_TRUE(Client::isValidEmail(L"john.doe@uklabs.co.uk"));

    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"invalid-email"),
                 invalid_argument);
}

TEST_F(ClientRegistrationFixture, IdentifierQueriesAndEntityEquality) {
    Client c1 = createSampleClient();
    Client c2(L"Another Name", L"12345678", L"2234567890", L"1990-01-01", L"Other", L"287654321", L"447911111111", L"other@uklabs.co.uk");
    Client c3(L"Bob Smith", L"87654321", L"2234567890", L"1990-01-01", L"Male", L"287654321", L"447911111111", L"bob@uklabs.co.uk");

    EXPECT_TRUE(c1.hasCitizenCardNumber(L"12345678"));
    EXPECT_FALSE(c1.hasCitizenCardNumber(L"87654321"));
    EXPECT_TRUE(c1.hasNhsNumber(L"1234567890"));
    EXPECT_TRUE(c1.hasTaxIdentificationNumber(L"987654321"));
    EXPECT_TRUE(c1 == c2);
    EXPECT_FALSE(c1 == c3);
    EXPECT_TRUE(c1 < c3);
}
