#ifndef LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H
#define LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/repositories/RegisteredTestRepository.h"
#include "infrastructure/memory/MemoryRepository.h"

using namespace std;

class MemoryRegisteredTestRepository
    : public RegisteredTestRepository,
      public MemoryRepository<RegisteredTest, RegisteredTestId> {
public:
    MemoryRegisteredTestRepository() = default;
    ~MemoryRegisteredTestRepository() override = default;

    using MemoryRepository<RegisteredTest, RegisteredTestId>::getById;

    optional<shared_ptr<RegisteredTest>> getById(const wstring &testId) override;

    list<shared_ptr<RegisteredTest>> findEligibleTests(const wstring &laboratoryCode) override;
    list<shared_ptr<RegisteredTest>> getPendingDiagnosis() override;

    list<shared_ptr<RegisteredTest>> getByClientCitizenCardNumber(
        const wstring &citizenCardNumber
    ) override;

    optional<shared_ptr<RegisteredTest>> getBySampleBarcode(
        const wstring &sampleBarcode
    ) override;
};

#endif // LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H
