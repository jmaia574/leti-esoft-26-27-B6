#ifndef LETI_ESOFT_26_27_B6_CLIENTSERVICEMOCK_H
#define LETI_ESOFT_26_27_B6_CLIENTSERVICEMOCK_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "gmock/gmock.h"
#include "domain/services/ClientService.h"
#include "../repositories/ClientRepositoryMock.h"

class ClientServiceMock : public ClientService {
public:
    ClientServiceMock()
        : ClientService(make_shared<::testing::NiceMock<ClientRepositoryMock>>()) {}

    MOCK_METHOD(shared_ptr<Client>, create, (const ClientDTO &dto), (override));
    MOCK_METHOD(Result, addOrUpdate, (shared_ptr<Client> obj), (override));
    MOCK_METHOD(optional<shared_ptr<Client>>, getByCitizenCardNumber, (const wstring &citizenCardNumber), (override));
    MOCK_METHOD(list<shared_ptr<Client>>, getAll, (), (override));
    MOCK_METHOD(Result, updatePersonalData, (const wstring &citizenCardNumber, const ClientDTO &dto), (override));
};

#endif // LETI_ESOFT_26_27_B6_CLIENTSERVICEMOCK_H
