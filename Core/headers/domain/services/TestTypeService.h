#ifndef LETI_ESOFT_26_27_B6_TESTTYPESERVICE_H
#define LETI_ESOFT_26_27_B6_TESTTYPESERVICE_H

#include <list>
#include <memory>
#include <string>
#include "domain/repositories/TestTypeRepository.h"

using namespace std;

class TestTypeService {
private:
    shared_ptr<TestTypeRepository> repo;

public:
    explicit TestTypeService(shared_ptr<TestTypeRepository> repo);
    virtual ~TestTypeService() = default;

    virtual Result save(shared_ptr<TestType> testType);

    virtual list<shared_ptr<TestType>> getAll();
    virtual list<shared_ptr<TestTypeParameter>> getParameters(
        const wstring &internalCode
    );
};

#endif // LETI_ESOFT_26_27_B6_TESTTYPESERVICE_H
