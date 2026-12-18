#include "domain/services/TestTypeService.h"
#include <stdexcept>
#include <utility>

TestTypeService::TestTypeService(shared_ptr<TestTypeRepository> repo)
    : repo(std::move(repo)) {
    if (!this->repo) {
        throw invalid_argument("TestTypeRepository cannot be null.");
    }
}

list<shared_ptr<TestType>> TestTypeService::getAll() {
    return this->repo->getAll();
}

list<shared_ptr<TestTypeParameter>> TestTypeService::getParameters(
    const wstring &internalCode
) {
    const auto found = this->repo->getById(internalCode);
    if (!found.has_value() || !found.value()) {
        throw invalid_argument("Test type not found.");
    }
    return found.value()->getTestTypeParameters();
}

Result TestTypeService::save(shared_ptr<TestType> testType) {
    return this->repo->save(testType);
}
