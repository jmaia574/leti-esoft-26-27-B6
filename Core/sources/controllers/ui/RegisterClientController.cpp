#include "controllers/ui/RegisterClientController.h"

#include <stdexcept>
#include "application/App.h"

RegisterClientController::RegisterClientController(const wstring &userToken)
    : AuthController(userToken) {
    if (!ensureUserHasRole(L"RECEPTIONIST")) {
        throw invalid_argument("Unauthorized role: Laboratory Receptionist authentication required.");
    }
}

RegisterClientController::RegisterClientController(const wstring &userToken, shared_ptr<ClientService> service)
    : AuthController(userToken), service(std::move(service)) {
    if (!ensureUserHasRole(L"RECEPTIONIST")) {
        throw invalid_argument("Unauthorized role: Laboratory Receptionist authentication required.");
    }
    if (!this->service) {
        throw invalid_argument("ClientService cannot be null.");
    }
}

shared_ptr<ClientService> RegisterClientController::resolveService() {
    if (!this->service) {
        App &app = App::getInstance();
        this->service = app.getClientService();
    }
    return this->service;
}

void RegisterClientController::createClient(const ClientDTO &dto) {
    shared_ptr<ClientService> activeService = resolveService();
    this->client = activeService->create(dto);
}

Result RegisterClientController::saveCreatedClient() {
    if (!this->client) {
        return Result::NOK(L"A client must be created first.");
    }
    shared_ptr<ClientService> activeService = resolveService();
    return activeService->addOrUpdate(this->client);
}
