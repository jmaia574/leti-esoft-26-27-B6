#include "domain/mappers/ClientMapper.h"

shared_ptr<Client> ClientMapper::toModel(const ClientDTO &dto) {
    return make_shared<Client>(
            dto.name,
            dto.citizenCardNumber,
            dto.nhsNumber,
            dto.birthDate,
            dto.sex,
            dto.taxIdentificationNumber,
            dto.phoneNumber,
            dto.email
    );
}
