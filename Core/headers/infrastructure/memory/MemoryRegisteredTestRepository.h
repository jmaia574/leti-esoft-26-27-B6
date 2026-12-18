#ifndef LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H
#define LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H

#include "domain/repositories/RegisteredTestRepository.h"
#include "infrastructure/memory/MemoryRepository.h"

class MemoryRegisteredTestRepository
    : public RegisteredTestRepository,
      public MemoryRepository<RegisteredTest, RegisteredTestId> {
public:
    MemoryRegisteredTestRepository() = default;
    ~MemoryRegisteredTestRepository() override = default;

    using MemoryRepository<RegisteredTest, RegisteredTestId>::getById;

    optional<shared_ptr<RegisteredTest>> getById(const wstring &testId) override;

    list<shared_ptr<RegisteredTest>> findEligibleTests(const wstring &laboratoryCode) override;
};

#endif // LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H
