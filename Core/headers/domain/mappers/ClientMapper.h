#ifndef LETI_ESOFT_26_27_B6_CLIENTMAPPER_H
#define LETI_ESOFT_26_27_B6_CLIENTMAPPER_H

#include <memory>
#include "domain/dto/ClientDTO.h"
#include "domain/model/Client.h"

using namespace std;

class ClientMapper {
public:
    // US20 - Convert ClientDTO into a validated Client domain model instance
    static shared_ptr<Client> toModel(const ClientDTO &dto);
};

#endif // LETI_ESOFT_26_27_B6_CLIENTMAPPER_H
