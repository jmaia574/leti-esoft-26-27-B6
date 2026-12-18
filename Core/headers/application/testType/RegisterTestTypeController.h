#ifndef LETI_ESOFT_26_27_B6_REGISTERTESTTYPECONTROLLER_H
#define LETI_ESOFT_26_27_B6_REGISTERTESTTYPECONTROLLER_H

#include <memory>
#include "domain/services/TestTypeService.h"

#include <string>

class RegisterTestTypeController {
private:
    std::shared_ptr<TestTypeService> service;

public:
    RegisterTestTypeController() = default;
    explicit RegisterTestTypeController(std::shared_ptr<TestTypeService> service);

    bool registerTestType(
        const std::wstring& internalCode,
        const std::wstring& nhsCode,
        const std::wstring& collectionMethodDescription
    );
};

#endif // LETI_ESOFT_26_27_B6_REGISTERTESTTYPECONTROLLER_H
