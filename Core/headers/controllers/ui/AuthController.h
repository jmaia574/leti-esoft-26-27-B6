#ifndef LETI_ESOFT_26_27_B6_AUTHCONTROLLER_H
#define LETI_ESOFT_26_27_B6_AUTHCONTROLLER_H

#include <string>

using namespace std;

class AuthController {
protected:
    wstring userToken;

    bool ensureUserTokenIsValid() const;

    bool ensureUserHasRole(const wstring &role) const;

    wstring getAuthenticatedEmployeeId() const;
    wstring getCurrentLaboratoryCode() const;

public:
    explicit AuthController(const wstring &userToken);
    virtual ~AuthController() = default;
};

#endif // LETI_ESOFT_26_27_B6_AUTHCONTROLLER_H
