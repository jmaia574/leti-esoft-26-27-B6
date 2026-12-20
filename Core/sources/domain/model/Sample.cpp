#include "domain/model/Sample.h"

#include <algorithm>
#include <cwctype>
#include <stdexcept>
#include "domain/shared/StringUtils.h"

namespace {
    bool isBlank(const std::wstring &value) {
        return std::all_of(value.begin(), value.end(), [](wchar_t ch) {
            return std::iswspace(ch) != 0;
        });
    }
}

Sample::Sample(const std::wstring &barcode, const std::wstring &employeeId)
    : barcode(barcode), employeeId(employeeId) {
    if (isBlank(barcode)) {
        throw std::invalid_argument("Sample barcode cannot be empty.");
    }
    if (isBlank(employeeId)) {
        throw std::invalid_argument("Sample employee ID cannot be empty.");
    }
}

const std::wstring &Sample::getBarcode() const {
    return this->barcode;
}

const std::wstring &Sample::getEmployeeId() const {
    return this->employeeId;
}

bool Sample::hasBarcode(const std::wstring &barcode) const {
    return StringUtils::trim(this->barcode) == StringUtils::trim(barcode);
}
