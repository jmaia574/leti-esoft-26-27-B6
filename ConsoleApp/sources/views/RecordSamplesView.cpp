#include "views/RecordSamplesView.h"
#include "controllers/ui/RecordSamplesController.h"
#include <exception>

RecordSamplesView::RecordSamplesView(const wstring &userToken)
    : BaseAuthView(userToken) {
    this->headers = {L"===== US40 - RECORD SAMPLES ====="};
}

int RecordSamplesView::renderBody() {
    try {
        RecordSamplesController ctrl(userToken);
        const auto eligibleTests = ctrl.getEligibleTests();

        if (eligibleTests.empty()) {
            utils.printLine(L"No eligible tests are available at the current laboratory.");
            utils.readEnterToContinue();
            return 0;
        }

        const vector<EligibleRegisteredTestDTO> tests(eligibleTests.begin(), eligibleTests.end());
        vector<wstring> options;
        for (const auto &test : tests) {
            options.push_back(test.testId + L" - " + test.clientName + L" - " +
                              test.citizenCardNumber + L" - " + test.testTypeDescription);
        }

        const auto index = utils.doSelection(L"Select a registered test:", options,
                                             true, L"Cancel registration");
        if (!wcin || !index || *index < 0) {
            utils.printLine(L"Operation cancelled!");
            return 0;
        }
        const auto &selected = tests.at(*index);

        int numberOfSamples;
        do {
            numberOfSamples = utils.readInteger(L"Number of collected samples");
            if (!wcin) return 0;
            if (numberOfSamples <= 0) {
                utils.printLine(L"The number of samples must be a positive integer.");
            }
        } while (numberOfSamples <= 0);

        utils.printEmptyLine();
        utils.printLine(L"Sample registration details:");
        utils.printLine(L"\tTest ID: " + selected.testId);
        utils.printLine(L"\tClient: " + selected.clientName);
        utils.printLine(L"\tCitizen Card Number: " + selected.citizenCardNumber);
        utils.printLine(L"\tTest type: " + selected.testTypeDescription);
        utils.printLine(L"\tNumber of samples: " + to_wstring(numberOfSamples));

        const bool confirmed = utils.readBoolean(L"Do you confirm the sample registration?");
        if (!wcin || !confirmed) {
            utils.printLine(L"Operation cancelled! No samples were recorded.");
            return 0;
        }

        const Result result = ctrl.recordSamples(selected.testId, numberOfSamples);
        if (result.isOK()) {
            utils.printLine(L"Samples recorded successfully!");
        } else {
            utils.printLine(L"Sample registration failed: " + result.getMessage());
        }
        utils.readEnterToContinue();
    } catch (const std::exception &e) {
        utils.printLine(string("Error: ") + e.what());
        if (wcin) utils.readEnterToContinue();
    }
    return 0;
}
