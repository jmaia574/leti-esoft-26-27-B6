#include "controllers/ui/AuthController.h"

#include <stdexcept>
#include "domain/shared/StringUtils.h"

AuthController::AuthController(const wstring &userToken) {
    this->userToken = StringUtils::trim(userToken);
    if (!ensureUserTokenIsValid()) {
        throw invalid_argument("Invalid argument: 'userToken' is not valid.");
    }
}

bool AuthController::ensureUserTokenIsValid() const {
    return StringUtils::ensureNotNullOrEmpty(this->userToken);
}

bool AuthController::ensureUserHasRole(const wstring &role) const {
    return StringUtils::trim(role) == StringUtils::trim(this->userToken);
}
