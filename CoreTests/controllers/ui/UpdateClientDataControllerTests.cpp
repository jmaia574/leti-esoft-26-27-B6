#include <memory>
#include <optional>
#include <stdexcept>
#include "gtest/gtest.h"
#include "application/App.h"
#include "controllers/ui/UpdateClientDataController.h"
#include "domain/dto/ClientDTO.h"
#include "domain/model/Client.h"
#include "domain/services/ClientService.h"
#include "infrastructure/memory/MemoryClientRepository.h"

class UpdateClientDataControllerFixture : public ::testing::Test {
protected:
    shared_ptr<MemoryClientRepository> repo;
    shared_ptr<ClientService> service;

    void SetUp() override {
        repo = make_shared<MemoryClientRepository>();
        service = make_shared<ClientService>(repo);

        shared_ptr<Client> initialClient = make_shared<Client>(
            L"John Doe",
            L"12345678",
            L"1234567890",
            L"1992-04-10",
            L"Male",
            L"987654321",
            L"447911123456",
            L"john.doe@uklabs.co.uk"
        );
        ASSERT_TRUE(repo->save(initialClient).isOK());
    }
};

TEST_F(UpdateClientDataControllerFixture, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(UpdateClientDataController(L""), invalid_argument);
    EXPECT_THROW(UpdateClientDataController(L"   ", service), invalid_argument);
    EXPECT_THROW(UpdateClientDataController(L"12345678", nullptr), invalid_argument);
}

TEST_F(UpdateClientDataControllerFixture, RetrievesAndUpdatesClientEndToEnd) {
    UpdateClientDataController unknownCtrl(L"99999999", service);
    EXPECT_FALSE(unknownCtrl.getClientData().has_value());

    UpdateClientDataController ctrl(L"12345678", service);
    const optional<ClientDTO> before = ctrl.getClientData();
    ASSERT_TRUE(before.has_value());
    EXPECT_EQ(before->name, L"John Doe");

    const ClientDTO updatedDto(
        L"Johnathan Doe",
        L"12345678",
        L"1234567890",
        L"1991-08-22",
        L"",
        L"987654321",
        L"447988776655",
        L"johnathan.doe@uklabs.co.uk"
    );
    EXPECT_TRUE(ctrl.updateClientData(updatedDto).isOK());

    const optional<ClientDTO> after = ctrl.getClientData();
    ASSERT_TRUE(after.has_value());
    EXPECT_EQ(after->name, L"Johnathan Doe");
    EXPECT_EQ(after->birthDate, L"1991-08-22");
    EXPECT_EQ(after->sex, L"");
    EXPECT_EQ(after->phoneNumber, L"447988776655");
    EXPECT_EQ(after->email, L"johnathan.doe@uklabs.co.uk");
    EXPECT_EQ(after->citizenCardNumber, L"12345678");
    EXPECT_EQ(after->nhsNumber, L"1234567890");
    EXPECT_EQ(after->taxIdentificationNumber, L"987654321");
}

TEST_F(UpdateClientDataControllerFixture, IsolatesTargetClientAndRejectsInvalidData) {
    shared_ptr<Client> otherClient = make_shared<Client>(
        L"Other Client",
        L"87654321",
        L"0987654321",
        L"1988-01-01",
        L"Female",
        L"123456789",
        L"447900000000",
        L"other@uklabs.co.uk"
    );
    ASSERT_TRUE(repo->save(otherClient).isOK());

    UpdateClientDataController ctrl(L"12345678", service);

    // Invalid date must be rejected without modifying stored state
    const ClientDTO invalidDto(
        L"Changed Name", L"12345678", L"1234567890", L"2999-01-01",
        L"Male", L"987654321", L"447911123456", L"john.doe@uklabs.co.uk"
    );
    EXPECT_TRUE(ctrl.updateClientData(invalidDto).isNOK());
    EXPECT_EQ(ctrl.getClientData()->name, L"John Doe");

    // DTO referencing another client's identifiers must only update the session client
    const ClientDTO tamperedDto(
        L"Updated John", L"87654321", L"0987654321", L"1992-04-10",
        L"Male", L"123456789", L"447911123456", L"updated.john@uklabs.co.uk"
    );
    EXPECT_TRUE(ctrl.updateClientData(tamperedDto).isOK());
    EXPECT_EQ(repo->getById(L"12345678").value()->getName(), L"Updated John");
    EXPECT_EQ(repo->getById(L"87654321").value()->getName(), L"Other Client");
}

TEST_F(UpdateClientDataControllerFixture, IntegratesWithAppSingletonAndRepositoryFactory) {
    shared_ptr<ClientService> appService = App::getInstance().getClientService();

    const wstring uniqueCc = L"30303030";
    shared_ptr<Client> appClient = appService->create(ClientDTO(
        L"Singleton Client",
        uniqueCc,
        L"3030303030",
        L"1990-07-07",
        L"Female",
        L"303030303",
        L"447930303030",
        L"singleton.client@uklabs.co.uk"
    ));
    ASSERT_TRUE(appService->addOrUpdate(appClient).isOK());

    UpdateClientDataController ctrl(uniqueCc);
    const optional<ClientDTO> before = ctrl.getClientData();
    ASSERT_TRUE(before.has_value());

    ClientDTO updated = before.value();
    updated.name = L"Singleton Client Updated";
    updated.email = L"singleton.updated@uklabs.co.uk";

    EXPECT_TRUE(ctrl.updateClientData(updated).isOK());
    EXPECT_EQ(ctrl.getClientData()->name, L"Singleton Client Updated");
    EXPECT_EQ(ctrl.getClientData()->email, L"singleton.updated@uklabs.co.uk");
}