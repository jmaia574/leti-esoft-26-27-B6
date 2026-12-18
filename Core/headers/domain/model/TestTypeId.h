#ifndef LETI_ESOFT_26_27_B6_TESTTYPEID_H
#define LETI_ESOFT_26_27_B6_TESTTYPEID_H

#include "domain/model/EntityId.h"
#include <algorithm>
#include <stdexcept>

class TestTypeId : public EntityId {
protected:
    bool isValueValid(const wstring &value) override {
        return isValidCode(value);
    }

public:
    static bool isValidCode(const wstring &value) {
        return value.size() == 4 &&
               std::all_of(value.begin(), value.end(), [](wchar_t character) {
                   return character >= L'0' && character <= L'9';
               });
    }

    explicit TestTypeId(const wstring &value) : EntityId(value) {
        if (!isValidCode(value)) {
            throw std::invalid_argument(
                "Internal Code must contain exactly four digits."
            );
        }

        this->setValue(value);
    }
};

#endif // LETI_ESOFT_26_27_B6_TESTTYPEID_H