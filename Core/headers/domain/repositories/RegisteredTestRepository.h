#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H

#include <memory>
#include <optional>
#include <string>
#include "domain/model/RegisteredTest.h"
#include "domain/model/RegisteredTestId.h"
#include "domain/repositories/Repository.h"

using namespace std;

class RegisteredTestRepository : virtual public Repository<RegisteredTest, RegisteredTestId> {
public:
    ~RegisteredTestRepository() override = default;

    using Repository<RegisteredTest, RegisteredTestId>::getById;

    virtual optional<shared_ptr<RegisteredTest>> getById(const wstring &testId) = 0;

    virtual optional<shared_ptr<RegisteredTest>> getBySampleBarcode(const wstring &sampleBarcode) = 0;
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H
