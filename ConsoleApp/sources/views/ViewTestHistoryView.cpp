#include "views/ViewTestHistoryView.h"

#include <exception>
#include <list>
#include <optional>
#include <vector>
#include "domain/dto/TestResultDTO.h"
#include "domain/dto/TestSummaryDTO.h"

using namespace std;

ViewTestHistoryView::ViewTestHistoryView(const wstring &citizenCardNumber)
    : BaseView(), citizenCardNumber(citizenCardNumber) {
    this->headers = {
        L"===== US31 - VIEW TEST HISTORY AND RESULTS ====="
    };
    this->ctrl = make_unique<ViewTestHistoryController>();
}

int ViewTestHistoryView::renderBody() {
    const list<TestSummaryDTO> summaryList =
        ctrl->getCompletedTests(this->citizenCardNumber);

    if (summaryList.empty()) {
        utils.printLine(
            L"No completed tests with a Specialist Doctor report are available yet."
        );
        utils.readEnterToContinue();
        return 0;
    }

    vector<TestSummaryDTO> completedTests(summaryList.begin(), summaryList.end());
    vector<wstring> options;
    options.reserve(completedTests.size());

    for (const TestSummaryDTO &test : completedTests) {
        options.push_back(
            test.testId +
            L" | Test Type: " + test.testTypeCode +
            L" | Sample Collection Date: " + test.sampleCollectionDate
        );
    }

    const optional<int> selectedIndex = utils.doSelection(
        L"Select a completed test to view its results and diagnosis report:",
        options,
        true,
        L"Return"
    );

    if (!wcin || !selectedIndex.has_value() || selectedIndex.value() < 0) {
        return 0;
    }

    const wstring selectedTestId = completedTests[selectedIndex.value()].testId;

    try {
        const TestResultDTO results =
            ctrl->getTestResults(this->citizenCardNumber, selectedTestId);

        utils.printEmptyLine();
        utils.printLine(L"===== TEST RESULTS AND DIAGNOSIS REPORT =====");
        utils.printLine(L"Sample Collection Date: " + results.sampleCollectionDate);
        utils.printEmptyLine();
        utils.printLine(L"Parameter Results:");
        for (const wstring &paramLine : results.parameterResults) {
            utils.printLine(L"\t- " + paramLine);
        }
        utils.printEmptyLine();
        utils.printLine(L"Diagnosis: " + results.diagnosis);
        utils.printLine(L"Specialist Doctor Report: " + results.reportText);
        utils.printEmptyLine();
    } catch (const exception &ex) {
        utils.printEmptyLine();
        utils.printLine(L"Error: " + utils.string2wstring(ex.what()));
    }

    utils.readEnterToContinue();
    return 0;
}
