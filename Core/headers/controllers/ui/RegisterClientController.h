#ifndef LETI_ESOFT_26_27_B6_REGISTERCLIENTCONTROLLER_H
#define LETI_ESOFT_26_27_B6_REGISTERCLIENTCONTROLLER_H

#include <memory>
#include "domain/dto/ClientDTO.h"
#include "domain/services/ClientService.h"
#include "domain/shared/Result.h"

using namespace std;

class RegisterClientController {
private:
    shared_ptr<ClientService> service;

public:
    RegisterClientController() = default;

    explicit RegisterClientController(shared_ptr<ClientService> service);

    Result registerClient(const ClientDTO &dto);
};

#endif // LETI_ESOFT_26_27_B6_REGISTERCLIENTCONTROLLER_H
