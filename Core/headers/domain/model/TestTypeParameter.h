#ifndef LETI_ESOFT_26_27_B6_TESTTYPEPARAMETER_H
#define LETI_ESOFT_26_27_B6_TESTTYPEPARAMETER_H

#include <memory>
#include "domain/parameter/Parameter.h"

class TestTypeParameter {
private:
    std::shared_ptr<Parameter> parameter;

public:
    explicit TestTypeParameter(std::shared_ptr<Parameter> parameter);

    std::shared_ptr<Parameter> getParameter() const;
};

#endif // LETI_ESOFT_26_27_B6_TESTTYPEPARAMETER_H