#include "domain/model/Sample.h"

#include <stdexcept>
#include "domain/shared/StringUtils.h"

Sample::Sample(const wstring &barcode) {
    const wstring trimmed = StringUtils::trim(barcode);
    validate(trimmed);
    this->barcode = trimmed;
}

void Sample::validate(const wstring &barcode) const {
    if (!isValidBarcode(barcode)) {
        throw invalid_argument(
            "Invalid sample barcode: must be 1 to 64 printable non-whitespace ASCII characters (Code 128)."
        );
    }
}

const wstring &Sample::getBarcode() const {
    return this->barcode;
}

bool Sample::hasBarcode(const wstring &barcode) const {
    return this->barcode == StringUtils::trim(barcode);
}

bool Sample::isValidBarcode(const wstring &barcode) {
    const wstring trimmed = StringUtils::trim(barcode);
    if (trimmed.empty() || trimmed.length() > 64) {
        return false;
    }
    for (wchar_t ch : trimmed) {
        // Code 128 printable ASCII characters excluding whitespace (33..126)
        if (ch < 33 || ch > 126) {
            return false;
        }
    }
    return true;
}
