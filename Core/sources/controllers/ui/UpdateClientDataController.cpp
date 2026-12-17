#include "controllers/ui/UpdateClientDataController.h"

#include <stdexcept>
#include <utility>

#include "application/App.h"
#include "domain/shared/StringUtils.h"

using namespace std;

// =====================================================
// Constructor - Resolve Service Through App
// =====================================================

UpdateClientDataController::UpdateClientDataController(
    const wstring &citizenCardNumber
) : citizenCardNumber(StringUtils::trim(citizenCardNumber)) {

    if (!StringUtils::ensureNotNullOrEmpty(this->citizenCardNumber)) {
        throw invalid_argument(
            "Invalid argument: 'citizenCardNumber' cannot be empty."
        );
    }
}

// =====================================================
// Constructor - Inject Service (Testing)
// =====================================================

UpdateClientDataController::UpdateClientDataController(
    const wstring &citizenCardNumber,
    shared_ptr<ClientService> service
) : citizenCardNumber(StringUtils::trim(citizenCardNumber)),
    service(std::move(service)) {

    if (!StringUtils::ensureNotNullOrEmpty(this->citizenCardNumber)) {
        throw invalid_argument(
            "Invalid argument: 'citizenCardNumber' cannot be empty."
        );
    }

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

    return activeService->getPersonalData(
        this->citizenCardNumber
    );
}

// =====================================================
// US30 - Update Client Personal Data
// =====================================================

Result UpdateClientDataController::updateClientData(
    const ClientDTO &dto
) {

    shared_ptr<ClientService> activeService =
        resolveService();

    // The target Client ID is obtained from the session's
    // citizenCardNumber, never from the submitted DTO.

    return activeService->updatePersonalData(
        this->citizenCardNumber,
        dto
    );
}