#include <memory>
#include <stdexcept>
#include "gtest/gtest.h"
#include "controllers/ui/RegisterClientController.h"
#include "domain/dto/ClientDTO.h"
#include "domain/services/ClientService.h"
#include "infrastructure/memory/MemoryClientRepository.h"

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

TEST_F(RegisterClientControllerFixture, RejectsEmptyOrUnauthorizedRole) {
    EXPECT_THROW(RegisterClientController(L"", service), invalid_argument);
    EXPECT_THROW(RegisterClientController(L"ADMIN", service), invalid_argument);
    EXPECT_THROW(RegisterClientController(L"CLIENT", service), invalid_argument);
}

TEST_F(RegisterClientControllerFixture, SaveBeforeCreateReturnsNOK) {
    RegisterClientController ctrl(L"RECEPTIONIST", service);
    EXPECT_TRUE(ctrl.saveCreatedClient().isNOK());
    EXPECT_TRUE(repo->isEmpty());
}

TEST_F(RegisterClientControllerFixture, RegistersValidClientWithAndWithoutSex) {
    RegisterClientController ctrl(L"RECEPTIONIST", service);

    EXPECT_NO_THROW(ctrl.createClient(validDto(L"12345678", L"1234567890", L"987654321", L"Male")));
    EXPECT_TRUE(ctrl.saveCreatedClient().isOK());
    EXPECT_EQ(repo->count(), 1);

    EXPECT_NO_THROW(ctrl.createClient(validDto(L"87654321", L"0987654321", L"123456789", L"")));
    EXPECT_TRUE(ctrl.saveCreatedClient().isOK());
    EXPECT_EQ(repo->count(), 2);
}

TEST_F(RegisterClientControllerFixture, RejectsDuplicatesAcrossCitizenCardNhsAndTif) {
    RegisterClientController ctrl(L"RECEPTIONIST", service);
    ctrl.createClient(validDto(L"12345678", L"1234567890", L"987654321"));
    ASSERT_TRUE(ctrl.saveCreatedClient().isOK());

    // Duplicate CC
    ctrl.createClient(validDto(L"12345678", L"1111111111", L"111111111"));
    EXPECT_TRUE(ctrl.saveCreatedClient().isNOK());

    // Duplicate NHS
    ctrl.createClient(validDto(L"22222222", L"1234567890", L"222222222"));
    EXPECT_TRUE(ctrl.saveCreatedClient().isNOK());

    // Duplicate TIF
    ctrl.createClient(validDto(L"33333333", L"3333333333", L"987654321"));
    EXPECT_TRUE(ctrl.saveCreatedClient().isNOK());

    EXPECT_EQ(repo->count(), 1);
}
