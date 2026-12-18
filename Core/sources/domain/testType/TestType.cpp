#include "domain/testType/TestType.h"

#include <algorithm>
#include <stdexcept>

TestType::TestType(
    const std::wstring& internalCode,
    const std::wstring& nhsCode,
    const std::wstring& collectionMethodDescription,
    const std::list<std::shared_ptr<TestTypeParameter>>& testTypeParameters
)
    : Entity<TestTypeId>(std::make_shared<TestTypeId>(internalCode)),
      nhsCode(nhsCode),
      collectionMethodDescription(collectionMethodDescription),
      testTypeParameters(testTypeParameters)
{
    if (!isValidNhsCode(nhsCode)) {
        throw std::invalid_argument(
            "NHS Code must contain exactly five alphanumeric characters."
        );
    }

    for (const auto& association : testTypeParameters) {
        if (!association) {
            throw std::invalid_argument(
                "Test type parameter cannot be null."
            );
        }
    }
}

const std::wstring& TestType::getInternalCode() const {
    return this->id->getValue();
}

const std::wstring& TestType::getNhsCode() const {
    return nhsCode;
}

const std::wstring& TestType::getCollectionMethodDescription() const {
    return collectionMethodDescription;
}

std::list<std::shared_ptr<TestTypeParameter>> TestType::getTestTypeParameters() const {
    return testTypeParameters;
}

bool TestType::isValidInternalCode(const std::wstring& internalCode) {
    return TestTypeId::isValidCode(internalCode);
}

bool TestType::isValidNhsCode(const std::wstring& nhsCode) {
    return nhsCode.size() == 5 &&
           std::all_of(
               nhsCode.begin(),
               nhsCode.end(),
               [](wchar_t character) {
                   return (character >= L'A' && character <= L'Z') ||
                          (character >= L'a' && character <= L'z') ||
                          (character >= L'0' && character <= L'9');
               }
           );
}