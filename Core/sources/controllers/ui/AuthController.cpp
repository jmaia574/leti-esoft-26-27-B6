#include "controllers/ui/AuthController.h"

#include <stdexcept>
#include "domain/shared/StringUtils.h"

namespace {
    // Fixed demonstration sessions. These are not production credentials.
    struct SimulatedSession {
        const wchar_t *token;
        const wchar_t *role;
        const wchar_t *employeeId;
        const wchar_t *laboratoryCode;
    };

    constexpr SimulatedSession sessions[] = {
        {L"RECEPTIONIST", L"RECEPTIONIST", L"", L""},
        {L"ADMIN", L"ADMIN", L"", L""},
        {L"ADMINISTRATOR", L"ADMINISTRATOR", L"", L""},
        {L"CLIENT", L"CLIENT", L"", L""},
        {L"MLT-LAB01", L"MEDICAL_LAB_TECHNICIAN", L"MLT01", L"LAB01"},
        {L"MLT-LAB02", L"MEDICAL_LAB_TECHNICIAN", L"MLT01", L"LAB02"}
    };

    const SimulatedSession *findSession(const wstring &token) {
        for (const auto &session : sessions) {
            if (token == session.token) {
                return &session;
            }
        }
        return nullptr;
    }
}

AuthController::AuthController(const wstring &userToken) {
    this->userToken = StringUtils::trim(userToken);
    if (!ensureUserTokenIsValid()) {
        throw invalid_argument("Invalid argument: 'userToken' is not valid.");
    }
}

bool AuthController::ensureUserTokenIsValid() const {
    return findSession(this->userToken) != nullptr;
}

bool AuthController::ensureUserHasRole(const wstring &role) const {
    const auto session = findSession(this->userToken);
    return session && StringUtils::trim(role) == session->role;
}

wstring AuthController::getAuthenticatedEmployeeId() const {
    const auto session = findSession(this->userToken);
    if (!session || session->employeeId[0] == L'\0') {
        throw invalid_argument("No authenticated employee ID is available.");
    }
    return session->employeeId;
}

wstring AuthController::getCurrentLaboratoryCode() const {
    const auto session = findSession(this->userToken);
    if (!session || session->laboratoryCode[0] == L'\0') {
        throw invalid_argument("No current laboratory is available.");
    }
    return session->laboratoryCode;
}
