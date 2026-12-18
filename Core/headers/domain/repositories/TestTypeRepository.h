#ifndef LETI_ESOFT_26_27_B6_TESTTYPEREPOSITORY_H
#define LETI_ESOFT_26_27_B6_TESTTYPEREPOSITORY_H

#include "domain/repositories/Repository.h"
#include "domain/testType/TestType.h"
#include "domain/model/TestTypeId.h"

class TestTypeRepository
    : virtual public Repository<TestType, TestTypeId> {
public:
    ~TestTypeRepository() override = default;

    using Repository<TestType, TestTypeId>::getById;

    virtual optional<shared_ptr<TestType>> getById(
        const wstring &internalCode
    ) = 0;
};

#endif // LETI_ESOFT_26_27_B6_TESTTYPEREPOSITORY_H