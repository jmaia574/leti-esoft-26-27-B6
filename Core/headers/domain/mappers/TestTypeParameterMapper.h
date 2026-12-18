#ifndef LETI_ESOFT_26_27_B6_TESTTYPEPARAMETERMAPPER_H
#define LETI_ESOFT_26_27_B6_TESTTYPEPARAMETERMAPPER_H

#include <memory>
#include "domain/dto/TestTypeParameterDTO.h"
#include "domain/model/TestTypeParameter.h"

using namespace std;

class TestTypeParameterMapper {
public:
    static TestTypeParameterDTO toDTO(
        const shared_ptr<TestTypeParameter> &testTypeParameter
    );
};

#endif // LETI_ESOFT_26_27_B6_TESTTYPEPARAMETERMAPPER_H