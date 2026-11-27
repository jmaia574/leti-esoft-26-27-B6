#ifndef LETI_ESOFT_26_27_B6_REGISTERCLIENTCONTROLLER_H
#define LETI_ESOFT_26_27_B6_REGISTERCLIENTCONTROLLER_H

#include <memory>
#include <string>
#include "controllers/ui/AuthController.h"
#include "domain/dto/ClientDTO.h"
#include "domain/model/Client.h"
#include "domain/services/ClientService.h"
#include "domain/shared/Result.h"

using namespace std;

class RegisterClientController : public AuthController {
private:
    shared_ptr<Client> client;
    shared_ptr<ClientService> service;

    shared_ptr<ClientService> resolveService();

public:
    explicit RegisterClientController(const wstring &userToken);

    RegisterClientController(const wstring &userToken, shared_ptr<ClientService> service);

    void createClient(const ClientDTO &dto);

    Result saveCreatedClient();
};

#endif // LETI_ESOFT_26_27_B6_REGISTERCLIENTCONTROLLER_H
