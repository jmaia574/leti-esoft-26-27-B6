#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/repositories/Repository.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/RegisteredTestId.h"

using namespace std;

class RegisteredTestRepository
    : virtual public Repository<RegisteredTest, RegisteredTestId> {
public:
    ~RegisteredTestRepository() override = default;

    using Repository<RegisteredTest, RegisteredTestId>::getById;

    virtual optional<shared_ptr<RegisteredTest>> getById(const wstring &testId) {
        if (!RegisteredTestId::isValidTestId(testId)) {
            return nullopt;
        }
        return this->getById(make_shared<RegisteredTestId>(testId));
    }

    virtual list<shared_ptr<RegisteredTest>> findEligibleTests(
        const wstring &laboratoryCode
    ) {
        list<shared_ptr<RegisteredTest>> eligibleTests;
        for (const auto &test : this->getAll()) {
            if (test && test->belongsToLaboratory(laboratoryCode)
                     && !test->hasSamples()) {
                eligibleTests.push_back(test);
            }
        }
        return eligibleTests;
    }

    virtual list<shared_ptr<RegisteredTest>> getPendingDiagnosis() {
        list<shared_ptr<RegisteredTest>> pending;
        for (const auto &test : this->getAll()) {
            if (test && test->isPendingDiagnosis()) {
                pending.push_back(test);
            }
        }
        return pending;
    }

    virtual list<shared_ptr<RegisteredTest>> getByClientCitizenCardNumber(
        const wstring &citizenCardNumber
    ) {
        list<shared_ptr<RegisteredTest>> matches;
        for (const auto &test : this->getAll()) {
            if (test && test->belongsToClient(citizenCardNumber)) {
                matches.push_back(test);
            }
        }
        return matches;
    }

    virtual optional<shared_ptr<RegisteredTest>> getBySampleBarcode(
        const wstring &sampleBarcode
    ) {
        for (const auto &test : this->getAll()) {
            if (test && test->hasSampleBarcode(sampleBarcode)) {
                return make_optional<shared_ptr<RegisteredTest>>(test);
            }
        }
        return nullopt;
    }
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORY_H
