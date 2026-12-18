#include "infrastructure/memory/MemoryRegisteredTestRepository.h"

optional<shared_ptr<RegisteredTest>> MemoryRegisteredTestRepository::getById(
    const wstring &testId
) {
    for (const auto &test : this->container) {
        if (test->hasTestId(testId)) {
            return test;
        }
    }
    return nullopt;
}

list<shared_ptr<RegisteredTest>> MemoryRegisteredTestRepository::findEligibleTests(
    const wstring &laboratoryCode
) {
    list<shared_ptr<RegisteredTest>> eligibleTests;

    for (const auto &test : this->container) {
        if (test->belongsToLaboratory(laboratoryCode) && !test->hasSamples()) {
            eligibleTests.push_back(test);
        }
    }

    return eligibleTests;
}
