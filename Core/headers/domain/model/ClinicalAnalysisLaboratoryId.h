#ifndef LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYID_H
#define LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYID_H

#include "domain/model/EntityId.h"
#include "domain/shared/StringUtils.h"

class ClinicalAnalysisLaboratoryId : public EntityId {
protected:
    bool isValueValid(const wstring &value) override {
        return isValidCode(value);
    }

public:
    static wstring toUpperAscii(const wstring &value) {
        wstring upper = value;
        for (wchar_t &ch : upper) {
            if (ch >= L'a' && ch <= L'z') {
                ch = static_cast<wchar_t>(ch - L'a' + L'A');
            }
        }
        return upper;
    }

    static bool isValidCode(const wstring &value) {
        const wstring trimmed = StringUtils::trim(value);
        if (trimmed.size() != 5) {
            return false;
        }
        for (wchar_t ch : trimmed) {
            const bool isAlphaNum = (ch >= L'A' && ch <= L'Z') ||
                                    (ch >= L'a' && ch <= L'z') ||
                                    (ch >= L'0' && ch <= L'9');
            if (!isAlphaNum) {
                return false;
            }
        }
        return true;
    }

    explicit ClinicalAnalysisLaboratoryId(const wstring &value)
        : EntityId(StringUtils::trim(value)) {
        this->setValue(StringUtils::trim(value));
    }

    bool operator==(const EntityId &other) const override {
        if (&other == this) {
            return true;
        }
        return toUpperAscii(this->getValue()) == toUpperAscii(other.getValue());
    }

    bool operator<(const EntityId &other) const override {
        return toUpperAscii(this->getValue()) < toUpperAscii(other.getValue());
    }
};

#endif // LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYID_H
