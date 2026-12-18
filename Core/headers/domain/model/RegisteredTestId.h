#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTESTID_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTESTID_H

#include <stdexcept>
#include <string>
#include "domain/model/EntityId.h"
#include "domain/shared/StringUtils.h"

using namespace std;

class RegisteredTestId : public EntityId {
protected:
    bool isValueValid(const wstring &value) override {
        return isValidTestId(value);
    }

public:
    explicit RegisteredTestId(const wstring &value) : EntityId(StringUtils::trim(value)) {
        const wstring trimmed = StringUtils::trim(value);
        if (!isValueValid(trimmed)) {
            throw invalid_argument(
                "Invalid registered test ID: must be 1 to 32 ASCII alphanumeric, '-' or '_' characters."
            );
        }
        this->setValue(trimmed);
    }

    static bool isValidTestId(const wstring &value) {
        const wstring trimmed = StringUtils::trim(value);
        if (trimmed.empty() || trimmed.length() > 32) {
            return false;
        }
        for (wchar_t ch : trimmed) {
            const bool isAlnum = (ch >= L'0' && ch <= L'9') ||
                                 (ch >= L'A' && ch <= L'Z') ||
                                 (ch >= L'a' && ch <= L'z') ||
                                 ch == L'-' || ch == L'_';
            if (!isAlnum) {
                return false;
            }
        }
        return true;
    }
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTESTID_H
