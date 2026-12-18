#ifndef LETI_ESOFT_26_27_B6_VIEWTESTHISTORYCONTROLLER_H
#define LETI_ESOFT_26_27_B6_VIEWTESTHISTORYCONTROLLER_H

#include <list>
#include <memory>
#include <string>
#include "domain/dto/TestResultDTO.h"
#include "domain/dto/TestSummaryDTO.h"
#include "domain/services/RegisteredTestService.h"

using namespace std;

class ViewTestHistoryController {
private:
    shared_ptr<RegisteredTestService> service;

public:
    ViewTestHistoryController() = default;

    explicit ViewTestHistoryController(shared_ptr<RegisteredTestService> service);

    list<TestSummaryDTO> getCompletedTests(const wstring &citizenCardNumber);

    TestResultDTO getTestResults(const wstring &citizenCardNumber,
                                 const wstring &testId);
};

#endif // LETI_ESOFT_26_27_B6_VIEWTESTHISTORYCONTROLLER_H
