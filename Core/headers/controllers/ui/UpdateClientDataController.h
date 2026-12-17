#ifndef LETI_ESOFT_26_27_B6_UPDATECLIENTDATACONTROLLER_H
#define LETI_ESOFT_26_27_B6_UPDATECLIENTDATACONTROLLER_H

#include <memory>
#include <optional>
#include <string>

#include "domain/dto/ClientDTO.h"
#include "domain/services/ClientService.h"
#include "domain/shared/Result.h"

using namespace std;

class UpdateClientDataController {
private:
    wstring citizenCardNumber;
    shared_ptr<ClientService> service;

    shared_ptr<ClientService> resolveService();

public:
    explicit UpdateClientDataController(const wstring &citizenCardNumber);

    UpdateClientDataController(
        const wstring &citizenCardNumber,
        shared_ptr<ClientService> service
    );

    optional<ClientDTO> getClientData();

    Result updateClientData(const ClientDTO &dto);
};

#endif // LETI_ESOFT_26_27_B6_UPDATECLIENTDATACONTROLLER_H