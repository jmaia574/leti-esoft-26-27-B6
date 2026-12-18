#ifndef LETI_ESOFT_26_27_B6_SIMULATEDNOTIFICATIONSERVICE_H
#define LETI_ESOFT_26_27_B6_SIMULATEDNOTIFICATIONSERVICE_H

#include <string>
#include <vector>
#include "domain/services/NotificationService.h"

using namespace std;

class SimulatedNotificationService : public NotificationService {
private:
    vector<wstring> sentNotifications;

public:
    SimulatedNotificationService() = default;
    ~SimulatedNotificationService() override = default;

    Result notifyClientResultsAvailable(
        const wstring &clientName,
        const wstring &phoneNumber,
        const wstring &email,
        const wstring &testId
    ) override;

    const vector<wstring> &getSentNotifications() const;
    void clear();
};

#endif // LETI_ESOFT_26_27_B6_SIMULATEDNOTIFICATIONSERVICE_H