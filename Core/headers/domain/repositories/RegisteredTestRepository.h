#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H

#include "domain/repositories/Repository.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/RegisteredTestId.h"

class RegisteredTestRepository
    : virtual public Repository<RegisteredTest, RegisteredTestId> {
public:
    ~RegisteredTestRepository() override = default;

    using Repository<RegisteredTest, RegisteredTestId>::getById;

    virtual optional<shared_ptr<RegisteredTest>> getById(const wstring &testId) = 0;

    virtual list<shared_ptr<RegisteredTest>> findEligibleTests(const wstring &laboratoryCode) = 0;
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H
