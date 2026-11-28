#include "controllers/ui/UpdateClientDataController.h"

#include <stdexcept>
#include <utility>

#include "application/App.h"
#include "domain/mappers/ClientMapper.h"

using namespace std;

// =====================================================
// Constructor - Resolve Service Through App
// =====================================================

UpdateClientDataController::UpdateClientDataController(
    const wstring &userToken
) : AuthController(userToken) {
}

// =====================================================
// Constructor - Inject Service (Testing)
// =====================================================

UpdateClientDataController::UpdateClientDataController(
    const wstring &userToken,
    shared_ptr<ClientService> service
) : AuthController(userToken),
    service(std::move(service)) {

    if (!this->service) {
        throw invalid_argument(
            "ClientService cannot be null."
        );
    }
}

// =====================================================
// Resolve ClientService
// =====================================================

shared_ptr<ClientService>
UpdateClientDataController::resolveService() {

    if (!this->service) {
        App &app = App::getInstance();

        this->service = app.getClientService();
    }

    return this->service;
}

// =====================================================
// US30 - Get Current Client Personal Data
// =====================================================

optional<ClientDTO>
UpdateClientDataController::getClientData() {

    shared_ptr<ClientService> activeService =
        resolveService();

    optional<shared_ptr<Client>> client =
        activeService->getByCitizenCardNumber(
            this->userToken
        );

    if (!client.has_value() || !client.value()) {
        return nullopt;
    }

    return ClientMapper::toDTO(client.value());
}

// =====================================================
// US30 - Update Authenticated Client Personal Data
// =====================================================

Result UpdateClientDataController::updateClientData(
    const ClientDTO &dto
) {

    shared_ptr<ClientService> activeService =
        resolveService();

    // The authenticated Client ID is obtained from
    // userToken, never from the submitted DTO.
    //
    // This prevents the client from selecting another
    // Client's ID through the update request.

    return activeService->updatePersonalData(
        this->userToken,
        dto
    );
}