#include "infrastructure/memory/MemoryTestTypeRepository.h"

namespace {
    wstring normalizeNhsCode(wstring code) {
        for (auto &character : code) {
            if (character >= L'a' && character <= L'z') {
                character = static_cast<wchar_t>(
                    character - L'a' + L'A'
                );
            }
        }
        return code;
    }
}

Result MemoryTestTypeRepository::save(shared_ptr<TestType> obj) {
    if (!obj) {
        return Result::NOK(L"Test type object not provided!");
    }

    const wstring nhsCode = normalizeNhsCode(obj->getNhsCode());

    for (const auto &existing : this->container) {
        if (existing != obj &&
            normalizeNhsCode(existing->getNhsCode()) == nhsCode) {
            return Result::NOK(
                L"A test type with the same NHS Code already exists."
            );
            }
    }

    return MemoryRepository<TestType, TestTypeId>::save(obj);
}

optional<shared_ptr<TestType>> MemoryTestTypeRepository::getById(
    const wstring &internalCode
) {
    for (const auto &obj : this->container) {
        if (obj->getInternalCode() == internalCode) {
            return obj;
        }
    }

    return nullopt;
}