#include "application/testType/RegisterTestTypeController.h"
#include "application/App.h"
#include <stdexcept>
#include <utility>

RegisterTestTypeController::RegisterTestTypeController(
    std::shared_ptr<TestTypeService> service
) : service(std::move(service)) {
    if (!this->service) {
        throw std::invalid_argument("TestTypeService cannot be null.");
    }
}

bool RegisterTestTypeController::registerTestType(
    const std::wstring& internalCode,
    const std::wstring& nhsCode,
    const std::wstring& collectionMethodDescription
) {
    if (!service) {
        service = App::getInstance().getTestTypeService();
    }

    const auto testType = std::make_shared<TestType>(
        internalCode, nhsCode, collectionMethodDescription
    );
    return service->save(testType).isOK();
}
