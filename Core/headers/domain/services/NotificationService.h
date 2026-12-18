#ifndef LETI_ESOFT_26_27_B6_NOTIFICATIONSERVICE_H
#define LETI_ESOFT_26_27_B6_NOTIFICATIONSERVICE_H

#include <string>
#include "domain/shared/Result.h"

using namespace std;

class NotificationService {
public:
    virtual ~NotificationService() = default;

    virtual Result notifyClientResultsAvailable(
        const wstring &clientName,
        const wstring &phoneNumber,
        const wstring &email,
        const wstring &testId
    ) = 0;
};

#endif // LETI_ESOFT_26_27_B6_NOTIFICATIONSERVICE_H