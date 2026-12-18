#ifndef LETI_ESOFT_26_27_B6_NOTIFICATIONSERVICEMOCK_H
#define LETI_ESOFT_26_27_B6_NOTIFICATIONSERVICEMOCK_H

#include "gmock/gmock.h"
#include "domain/services/NotificationService.h"

class NotificationServiceMock : public NotificationService {
public:
    MOCK_METHOD(
        Result,
        notifyClientResultsAvailable,
        (const wstring &clientName,
         const wstring &phoneNumber,
         const wstring &email,
         const wstring &testId),
        (override)
    );
};

#endif // LETI_ESOFT_26_27_B6_NOTIFICATIONSERVICEMOCK_H