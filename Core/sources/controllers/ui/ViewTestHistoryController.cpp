#include "controllers/ui/ViewTestHistoryController.h"

#include <stdexcept>
#include <utility>
#include "application/App.h"
#include "domain/mappers/RegisteredTestMapper.h"

ViewTestHistoryController::ViewTestHistoryController(
    shared_ptr<RegisteredTestService> service
) : service(std::move(service)) {
    if (!this->service) {
        throw invalid_argument("RegisteredTestService cannot be null.");
    }
}

list<TestSummaryDTO> ViewTestHistoryController::getCompletedTests(
    const wstring &citizenCardNumber
) {
    if (!this->service) {
        App &app = App::getInstance();
        this->service = app.getRegisteredTestService();
    }

    const list<shared_ptr<RegisteredTest>> completedTests =
        this->service->getCompletedTestsByClient(citizenCardNumber);

    return RegisteredTestMapper::toSummaryDTO(completedTests);
}

TestResultDTO ViewTestHistoryController::getTestResults(
    const wstring &citizenCardNumber,
    const wstring &testId
) {
    if (!this->service) {
        App &app = App::getInstance();
        this->service = app.getRegisteredTestService();
    }

    const shared_ptr<RegisteredTest> test =
        this->service->getCompletedTestById(citizenCardNumber, testId);

    if (!test) {
        throw invalid_argument("Selected completed test is not available.");
    }

    return RegisteredTestMapper::toResultDTO(test);
}
