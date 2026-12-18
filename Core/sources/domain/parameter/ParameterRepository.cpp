//
// ParameterRepository.cpp
// US11 - Register Parameter
// LETI-ESOFT 2026/2027 - Team B6
//

#include "domain/parameter/ParameterRepository.h"

#include <algorithm>
#include <utility>

// =====================================================
// Check if a parameter ID already exists
// =====================================================

bool ParameterRepository::existsByID(const std::wstring& ID) const {
    return findByID(ID) != nullptr;
}

// =====================================================
// Add a new parameter
// =====================================================

bool ParameterRepository::add(const Parameter& parameter) {
    return add(std::make_shared<Parameter>(parameter));
}

bool ParameterRepository::add(std::shared_ptr<Parameter> parameter) {
    if (!parameter || existsByID(parameter->getID())) {
        return false;
    }

    parameters.push_back(std::move(parameter));
    return true;
}

// =====================================================
// Find a parameter by ID
// =====================================================

const Parameter* ParameterRepository::findByID(
    const std::wstring& ID
) const {
    auto it = std::find_if(
        parameters.begin(),
        parameters.end(),
        [&ID](const std::shared_ptr<Parameter>& parameter) {
            return parameter->getID() == ID;
        }
    );

    if (it == parameters.end()) {
        return nullptr;
    }

    return it->get();
}

// =====================================================
// Count registered parameters
// =====================================================

std::size_t ParameterRepository::count() const {
    return parameters.size();
}