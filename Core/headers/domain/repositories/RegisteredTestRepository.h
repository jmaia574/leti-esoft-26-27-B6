#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H

#include "domain/repositories/Repository.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/RegisteredTestId.h"

class RegisteredTestRepository
    : virtual public Repository<RegisteredTest, RegisteredTestId> {
public:
    ~RegisteredTestRepository() override = default;
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H