#include "domain/mappers/TestTypeMapper.h"
#include <stdexcept>

TestTypeDTO TestTypeMapper::toDTO(
    const shared_ptr<TestType> &testType
) {
    if (!testType) {
        throw invalid_argument("Test type cannot be null.");
    }

    return TestTypeDTO(
        testType->getInternalCode(),
        testType->getNhsCode(),
        testType->getCollectionMethodDescription()
    );
}