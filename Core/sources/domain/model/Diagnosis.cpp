#include "domain/model/Diagnosis.h"

#include <stdexcept>
#include "domain/shared/StringUtils.h"

Diagnosis::Diagnosis(const wstring &description) {
    const wstring trimmed = StringUtils::trim(description);
    validate(trimmed);
    this->description = trimmed;
}

void Diagnosis::validate(const wstring &description) const {
    if (!isValidDescription(description)) {
        throw invalid_argument(
            "Invalid diagnosis: must be non-empty and at most 1000 characters."
        );
    }
}

const wstring &Diagnosis::getDescription() const {
    return this->description;
}

bool Diagnosis::isValidDescription(const wstring &description) {
    const wstring trimmed = StringUtils::trim(description);
    return !trimmed.empty() && trimmed.length() <= 1000;
}