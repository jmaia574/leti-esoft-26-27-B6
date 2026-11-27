#ifndef LETI_ESOFT_26_27_B6_CLIENTREPOSITORYMOCK_H
#define LETI_ESOFT_26_27_B6_CLIENTREPOSITORYMOCK_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/model/Client.h"
#include "domain/repositories/ClientRepository.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

class ClientRepositoryMock : public ClientRepository {
public:
    MOCK_METHOD(optional<shared_ptr<Client>>, getById, (const wstring &), (override));
    MOCK_METHOD(optional<shared_ptr<Client>>, getById, (shared_ptr<ClientId>), (override));
    MOCK_METHOD(optional<shared_ptr<Client>>, getByNhsNumber, (const wstring &), (override));
    MOCK_METHOD(optional<shared_ptr<Client>>, getByTaxIdentificationNumber, (const wstring &), (override));
    MOCK_METHOD(Result, save, (shared_ptr<Client>), (override));
    MOCK_METHOD(Result, remove, (shared_ptr<Client>), (override));
    MOCK_METHOD(list<shared_ptr<Client>>, getAll, (), (override));
    MOCK_METHOD(bool, isEmpty, (), (override));
    MOCK_METHOD(long, count, (), (override));
};

#endif // LETI_ESOFT_26_27_B6_CLIENTREPOSITORYMOCK_H
