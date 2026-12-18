#ifndef LETI_ESOFT_26_27_B6_TESTTYPE_H
#define LETI_ESOFT_26_27_B6_TESTTYPE_H

#include <string>
#include <memory>
#include <list>
#include "domain/model/Entity.h"
#include "domain/model/TestTypeId.h"
#include "domain/model/TestTypeParameter.h"

class TestType : public Entity<TestTypeId> {
private:
    std::wstring nhsCode;
    std::wstring collectionMethodDescription;
    std::list<std::shared_ptr<TestTypeParameter>> testTypeParameters;

public:
    TestType(
        const std::wstring& internalCode,
        const std::wstring& nhsCode,
        const std::wstring& collectionMethodDescription,
        const std::list<std::shared_ptr<TestTypeParameter>>& testTypeParameters = {}
    );

    const std::wstring& getInternalCode() const;
    const std::wstring& getNhsCode() const;
    const std::wstring& getCollectionMethodDescription() const;

    std::list<std::shared_ptr<TestTypeParameter>> getTestTypeParameters() const;

    static bool isValidInternalCode(const std::wstring& internalCode);
    static bool isValidNhsCode(const std::wstring& nhsCode);
};

#endif // LETI_ESOFT_26_27_B6_TESTTYPE_H