#include <memory>
#include <optional>
#include <stdexcept>
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "application/App.h"
#include "controllers/ui/RegisterClientController.h"
#include "domain/dto/ClientDTO.h"
#include "domain/services/ClientService.h"
#include "infrastructure/memory/MemoryClientRepository.h"
#include "../../domain/services/ClientServiceMock.h"

using ::testing::_;
using ::testing::Return;

class RegisterClientControllerFixture : public ::testing::Test {
protected:
    shared_ptr<MemoryClientRepository> repo;
    shared_ptr<ClientService> service;

    void SetUp() override {
        repo = make_shared<MemoryClientRepository>();
        service = make_shared<ClientService>(repo);
    }

    ClientDTO validDto(const wstring &cc = L"12345678",
                       const wstring &nhs = L"1234567890",
                       const wstring &tif = L"987654321",
                       const wstring &sex = L"Male") {
        return ClientDTO(L"John Doe", cc, nhs, L"1992-04-10", sex, tif, L"447911123456", L"john.doe@uklabs.co.uk");
    }
};

TEST_F(RegisterClientControllerFixture, RejectsNullServiceAndDelegatesToMockedService) {
    EXPECT_THROW(RegisterClientController(nullptr), invalid_argument);

    auto mockService = make_shared<ClientServiceMock>();
    RegisterClientController ctrl(mockService);
    ClientDTO dto = validDto();
    auto created = make_shared<Client>(
        dto.name, dto.citizenCardNumber, dto.nhsNumber, dto.birthDate,
        dto.sex, dto.taxIdentificationNumber, dto.phoneNumber, dto.email
    );

    EXPECT_CALL(*mockService, create(_)).Times(1).WillOnce(Return(created));
    EXPECT_CALL(*mockService, addOrUpdate(created)).Times(1).WillOnce(Return(Result::OK()));

    EXPECT_TRUE(ctrl.registerClient(dto).isOK());
}

TEST_F(RegisterClientControllerFixture, RegistersValidClientsWithAndWithoutOptionalSex) {
    RegisterClientController ctrl(service);

    EXPECT_TRUE(ctrl.registerClient(validDto(L"12345678", L"1234567890", L"987654321", L"Male")).isOK());
    EXPECT_TRUE(ctrl.registerClient(validDto(L"87654321", L"0987654321", L"123456789", L"")).isOK());
    EXPECT_EQ(repo->count(), 2);
}

TEST_F(RegisterClientControllerFixture, RejectsInvalidDataAndDuplicatesLeavingRepositoryUnchanged) {
    RegisterClientController ctrl(service);
    ASSERT_TRUE(ctrl.registerClient(validDto(L"12345678", L"1234567890", L"987654321")).isOK());

    EXPECT_THROW(ctrl.registerClient(validDto(L"123", L"1111111111", L"111111111")), invalid_argument);
    EXPECT_TRUE(ctrl.registerClient(validDto(L"12345678", L"1111111111", L"111111111")).isNOK());
    EXPECT_TRUE(ctrl.registerClient(validDto(L"22222222", L"1234567890", L"222222222")).isNOK());
    EXPECT_TRUE(ctrl.registerClient(validDto(L"33333333", L"3333333333", L"987654321")).isNOK());
    EXPECT_EQ(repo->count(), 1);
}

TEST_F(RegisterClientControllerFixture, ResolvesServiceViaAppSingletonByDefault) {
    RegisterClientController ctrl;
    const wstring uniqueCc = L"99887766";

    EXPECT_TRUE(ctrl.registerClient(validDto(uniqueCc, L"9988776655", L"998877665", L"Prefer not to say")).isOK());

    auto found = App::getInstance().getClientService()->getByCitizenCardNumber(uniqueCc);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found.value()->getSex(), L"Prefer not to say");
}
