#include <stdexcept>
#include "gtest/gtest.h"
#include "domain/dto/ClientDTO.h"
#include "domain/mappers/ClientMapper.h"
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

TEST_F(ClientRegistrationFixture, CreatesValidClientTrimsAndNormalizesOptionalSex) {
    // AC20-2 & AC20-8: trims fields, normalizes sex, and accepts empty/optional sex
    Client withSex(
        L"  Alice Johnson  ", L"  12345678  ", L"  1234567890  ", L"  1995-06-15  ",
        L"  prefer not to say  ", L"  987654321  ", L"  447911123456  ", L"  alice@uklabs.co.uk  "
    );
    EXPECT_EQ(withSex.getName(), L"Alice Johnson");
    EXPECT_EQ(withSex.getCitizenCardNumber(), L"12345678");
    EXPECT_EQ(withSex.getSex(), L"Prefer not to say");
    EXPECT_EQ(createSampleClient(L"female").getSex(), L"Female");
    EXPECT_EQ(createSampleClient(L"").getSex(), L"");
    EXPECT_EQ(createSampleClient(L"   ").getSex(), L"");
}

TEST_F(ClientRegistrationFixture, RejectsInvalidIdentifiersAndContactFormats) {
    // Name, Citizen Card, NHS, Sex, TIF, Phone, and E-mail local invariants
    EXPECT_THROW(Client(L"   ", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"), invalid_argument);
    EXPECT_THROW(Client(wstring(81, L'A'), L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"), invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"1234ABCD", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"), invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"123456789", L"1995-06-15", L"", L"987654321", L"447911123456", L"a@b.co"), invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"Unknown", L"987654321", L"447911123456", L"a@b.co"), invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"12345678", L"447911123456", L"a@b.co"), invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"12345678", L"a@b.co"), invalid_argument);
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"1995-06-15", L"", L"987654321", L"447911123456", L"user@domain..com"), invalid_argument);
}

TEST_F(ClientRegistrationFixture, ValidatesBirthDateCalendarLeapYearAndBounds) {
    EXPECT_TRUE(Client::isValidBirthDate(L"2000-02-29"));
    EXPECT_FALSE(Client::isValidBirthDate(L"2023-02-29"));
    EXPECT_FALSE(Client::isValidBirthDate(L"1995-04-31"));
    EXPECT_FALSE(Client::isValidBirthDate(L"2999-01-01"));
    EXPECT_FALSE(Client::isValidBirthDate(L"1800-01-01"));
    EXPECT_THROW(Client(L"Alice", L"12345678", L"1234567890", L"2023-02-29", L"", L"987654321", L"447911123456", L"a@b.co"), invalid_argument);
}

TEST_F(ClientRegistrationFixture, SupportsIdentifierPredicatesAndEntityEquality) {
    Client c1 = createSampleClient();
    Client c2(L"Other", L"12345678", L"2234567890", L"1990-01-01", L"Other", L"287654321", L"447911111111", L"other@uklabs.co.uk");
    Client c3(L"Bob", L"87654321", L"2234567890", L"1990-01-01", L"Male", L"287654321", L"447911111111", L"bob@uklabs.co.uk");

    EXPECT_TRUE(c1.hasCitizenCardNumber(L"12345678"));
    EXPECT_TRUE(c1.hasNhsNumber(L"1234567890"));
    EXPECT_TRUE(c1.hasTaxIdentificationNumber(L"987654321"));
    EXPECT_TRUE(c1 == c2);
    EXPECT_FALSE(c1 == c3);
    EXPECT_TRUE(c1 < c3);
}

TEST_F(ClientRegistrationFixture, MapperConvertsDTOToModelAndBack) {
    ClientDTO dto(
        L"Bob Smith", L"87654321", L"0987654321", L"1988-03-22",
        L"male", L"123456789", L"447922222222", L"bob.smith@uklabs.co.uk"
    );

    shared_ptr<Client> model = ClientMapper::toModel(dto);
    ASSERT_NE(model, nullptr);
    EXPECT_EQ(model->getSex(), L"Male");

    ClientDTO roundTrip = ClientMapper::toDTO(model);
    EXPECT_EQ(roundTrip.citizenCardNumber, L"87654321");
    EXPECT_EQ(roundTrip.nhsNumber, L"0987654321");
    EXPECT_THROW(ClientMapper::toDTO(nullptr), invalid_argument);
}
