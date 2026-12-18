#ifndef LETI_ESOFT_26_27_B6_MEMORYTESTTYPEREPOSITORY_H
#define LETI_ESOFT_26_27_B6_MEMORYTESTTYPEREPOSITORY_H

#include "domain/repositories/TestTypeRepository.h"
#include "infrastructure/memory/MemoryRepository.h"

class MemoryTestTypeRepository
    : public TestTypeRepository,
      public MemoryRepository<TestType, TestTypeId> {
public:
    MemoryTestTypeRepository() = default;
    ~MemoryTestTypeRepository() override = default;

    using MemoryRepository<TestType, TestTypeId>::getById;

    Result save(shared_ptr<TestType> obj) override;

    optional<shared_ptr<TestType>> getById(
        const wstring &internalCode
    ) override;
};

#endif // LETI_ESOFT_26_27_B6_MEMORYTESTTYPEREPOSITORY_H