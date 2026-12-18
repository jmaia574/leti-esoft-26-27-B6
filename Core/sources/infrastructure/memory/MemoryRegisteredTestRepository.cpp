#include "infrastructure/memory/MemoryRegisteredTestRepository.h"

optional<shared_ptr<RegisteredTest>>
MemoryRegisteredTestRepository::getById(const wstring &testId) {
    for (const shared_ptr<RegisteredTest> &test : this->container) {
        if (test && test->hasTestId(testId)) {
            return make_optional<shared_ptr<RegisteredTest>>(test);
        }
    }
    return nullopt;
}

list<shared_ptr<RegisteredTest>>
MemoryRegisteredTestRepository::getPendingDiagnosis() {
    list<shared_ptr<RegisteredTest>> pending;
    for (const shared_ptr<RegisteredTest> &test : this->container) {
        if (test && test->isPendingDiagnosis()) {
            pending.push_back(test);
        }
    }
    return pending;
}

list<shared_ptr<RegisteredTest>>
MemoryRegisteredTestRepository::getByClientCitizenCardNumber(
    const wstring &citizenCardNumber
) {
    list<shared_ptr<RegisteredTest>> matches;
    for (const shared_ptr<RegisteredTest> &test : this->container) {
        if (test && test->belongsToClient(citizenCardNumber)) {
            matches.push_back(test);
        }
    }
    return matches;
}