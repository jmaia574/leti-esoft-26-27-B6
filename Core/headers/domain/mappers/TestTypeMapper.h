#ifndef LETI_ESOFT_26_27_B6_TESTTYPEMAPPER_H
#define LETI_ESOFT_26_27_B6_TESTTYPEMAPPER_H

#include <memory>
#include "domain/dto/TestTypeDTO.h"
#include "domain/testType/TestType.h"

using namespace std;

class TestTypeMapper {
public:
    static TestTypeDTO toDTO(
        const shared_ptr<TestType> &testType
    );
};

#endif // LETI_ESOFT_26_27_B6_TESTTYPEMAPPER_H