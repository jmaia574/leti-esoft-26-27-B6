#include "domain/model/TestTypeParameter.h"
#include <stdexcept>

TestTypeParameter::TestTypeParameter(std::shared_ptr<Parameter> parameter) {
    if (!parameter) {
        throw std::invalid_argument("Parameter cannot be null.");
    }

    this->parameter = parameter;
}

std::shared_ptr<Parameter> TestTypeParameter::getParameter() const {
    return this->parameter;
}