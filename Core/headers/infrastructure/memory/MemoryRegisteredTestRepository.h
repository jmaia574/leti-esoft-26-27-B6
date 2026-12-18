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
};

#endif // LETI_ESOFT_26_27_B6_MEMORYREGISTEREDTESTREPOSITORY_H