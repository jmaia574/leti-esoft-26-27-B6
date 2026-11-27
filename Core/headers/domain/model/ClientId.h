#ifndef LETI_ESOFT_26_27_B6_CLIENTID_H
#define LETI_ESOFT_26_27_B6_CLIENTID_H

#include "domain/model/EntityId.h"
#include "domain/shared/StringUtils.h"

class ClientId : public EntityId {
protected:
    bool isValueValid(const wstring &value) override {
        return isValidCitizenCardNumber(value);
    }

public:
    static bool isValidCitizenCardNumber(const wstring &value) {
        const wstring trimmed = StringUtils::trim(value);
        if (trimmed.length() < 8 || trimmed.length() > 16) {
            return false;
        }
        for (wchar_t ch : trimmed) {
            if (ch < L'0' || ch > L'9') {
                return false;
            }
        }
        return true;
    }

    explicit ClientId(const wstring &value) : EntityId(StringUtils::trim(value)) {
        this->setValue(StringUtils::trim(value));
    }
};

#endif // LETI_ESOFT_26_27_B6_CLIENTID_H
