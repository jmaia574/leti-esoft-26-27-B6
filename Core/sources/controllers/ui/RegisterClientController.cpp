#include "controllers/ui/RegisterClientController.h"

#include <stdexcept>
#include <utility>
#include "application/App.h"
#include "domain/model/Client.h"

RegisterClientController::RegisterClientController(shared_ptr<ClientService> service)
    : service(std::move(service)) {
    if (!this->service) {
        throw invalid_argument("ClientService cannot be null.");
    }
}

Result RegisterClientController::registerClient(const ClientDTO &dto) {
    if (!this->service) {
        App &app = App::getInstance();
        this->service = app.getClientService();
    }
    shared_ptr<Client> client = this->service->create(dto);
    return this->service->addOrUpdate(client);
}
