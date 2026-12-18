#include "domain/mappers/TestTypeParameterMapper.h"
#include <stdexcept>

TestTypeParameterDTO TestTypeParameterMapper::toDTO(
    const shared_ptr<TestTypeParameter> &testTypeParameter
) {
    if (!testTypeParameter) {
        throw invalid_argument("Test type parameter cannot be null.");
    }

    const auto parameter = testTypeParameter->getParameter();

    return TestTypeParameterDTO(
        parameter->getID(),
        parameter->getName()
    );
}