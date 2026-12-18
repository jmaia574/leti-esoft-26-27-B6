#include "infrastructure/notification/SimulatedNotificationService.h"

#include "domain/shared/StringUtils.h"

Result SimulatedNotificationService::notifyClientResultsAvailable(
    const wstring &clientName,
    const wstring &phoneNumber,
    const wstring &email,
    const wstring &testId
) {
    const wstring trimmedName = StringUtils::trim(clientName);
    const wstring trimmedPhone = StringUtils::trim(phoneNumber);
    const wstring trimmedEmail = StringUtils::trim(email);
    const wstring trimmedTestId = StringUtils::trim(testId);

    if (trimmedTestId.empty()) {
        return Result::NOK(L"Cannot notify client: test identifier is missing.");
    }

    if (trimmedPhone.empty() && trimmedEmail.empty()) {
        return Result::NOK(L"Cannot notify client: no SMS or e-mail contact available.");
    }

    const wstring record =
        L"[SMS: " + trimmedPhone + L" | E-mail: " + trimmedEmail + L"] " +
        L"Dear " + trimmedName +
        L", the clinical analysis results and specialist doctor report for test " +
        trimmedTestId +
        L" are now available in the UKLabsMS application.";

    this->sentNotifications.push_back(record);
    return Result::OK();
}

const vector<wstring> &SimulatedNotificationService::getSentNotifications() const {
    return this->sentNotifications;
}

void SimulatedNotificationService::clear() {
    this->sentNotifications.clear();
}