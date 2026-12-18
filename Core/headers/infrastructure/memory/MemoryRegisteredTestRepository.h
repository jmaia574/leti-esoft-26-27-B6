#ifndef LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H
#define LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H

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

    Result save(shared_ptr<RegisteredTest> obj) override;

    optional<shared_ptr<RegisteredTest>> getById(const wstring &testId) override;

    optional<shared_ptr<RegisteredTest>> getBySampleBarcode(const wstring &sampleBarcode) override;
};

#endif // LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H
