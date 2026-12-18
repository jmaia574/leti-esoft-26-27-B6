#include "views/RecordTestResultsView.h"

#include <iomanip>
#include <list>
#include <optional>
#include <sstream>
#include <stdexcept>
#include "domain/dto/ParameterResultDTO.h"
#include "domain/dto/TestForAnalysisDTO.h"
#include "domain/dto/TestParameterDTO.h"

RecordTestResultsView::RecordTestResultsView() : BaseView() {
    this->headers = {L"===== US50 - RECORD TEST RESULTS ====="};
    this->ctrl = make_unique<RecordTestResultsController>();
}

void RecordTestResultsView::displayTestDetails(const TestForAnalysisDTO &testDTO) {
    utils.printEmptyLine();
    utils.printLine(L"Test ID: " + testDTO.testId);
    utils.printLine(L"Client: " + testDTO.clientName);
    utils.printLine(L"Test Type: " + testDTO.testTypeCode);
    utils.printLine(L"Sample Collection Date: " + testDTO.sampleCollectionDate);
    utils.printLine(L"Prescribed Parameters:");

    for (const TestParameterDTO &param : testDTO.parameters) {
        wostringstream line;
        line << L"  - [" << param.parameterId << L"] " << param.parameterName
             << L" (" << param.metric << L", "
             << (param.isNumeric ? L"Numeric" : L"Qualitative") << L")";
        if (param.isNumeric && param.minimumReferenceValue.has_value() && param.maximumReferenceValue.has_value()) {
            line << L" | Ref: [" << fixed << setprecision(2)
                 << param.minimumReferenceValue.value() << L" - "
                 << param.maximumReferenceValue.value() << L"]";
        }
        if (param.alreadyRecorded) {
            line << L" -> RECORDED: " << param.recordedValue
                 << L" at " << param.recordedAt
                 << L" (" << param.referenceRangeStatus << L")";
        } else {
            line << L" -> PENDING";
        }
        utils.printLine(line.str());
    }
}

int RecordTestResultsView::renderBody() {
    bool exit = false;
    do {
        const wstring sampleBarcode = utils.readNonEmptyLine(L"Sample Barcode Number");
        if (!wcin) {
            return 0;
        }

        const optional<TestForAnalysisDTO> found = ctrl->getTestBySampleBarcode(sampleBarcode);
        if (!found.has_value()) {
            utils.printLine(L"Error: No registered test found for sample barcode: " + sampleBarcode);
            exit = !utils.readBoolean(L"Do you want to retry?");
            continue;
        }

        const TestForAnalysisDTO &testDTO = found.value();
        displayTestDetails(testDTO);

        if (testDTO.reportFinalized) {
            utils.printLine(L"Error: The diagnostic report for this test has already been finalized.");
            utils.readEnterToContinue();
            return 0;
        }

        if (testDTO.analysisComplete) {
            utils.printLine(L"All prescribed parameters for this test already have recorded results.");
            utils.readEnterToContinue();
            return 0;
        }

        utils.printEmptyLine();
        utils.printLine(L"Enter obtained value and analysis date/time (YYYY-MM-DD HH:MM) for each pending parameter:");

        list<ParameterResultDTO> resultDTOs;
        for (const TestParameterDTO &param : testDTO.parameters) {
            if (param.alreadyRecorded) {
                continue;
            }
            utils.printEmptyLine();
            utils.printLine(L"Parameter: [" + param.parameterId + L"] " + param.parameterName
                            + L" (" + param.metric + L")");
            const wstring value = utils.readNonEmptyLine(
                    param.isNumeric
                        ? L"Obtained Numeric Value"
                        : L"Obtained Qualitative Value (e.g., Positive / Negative)"
            );
            const wstring recordedAt = utils.readNonEmptyLine(
                    L"Chemical Analysis Date and Time (YYYY-MM-DD HH:MM)"
            );
            if (!wcin) {
                return 0;
            }
            resultDTOs.emplace_back(param.parameterId, value, recordedAt);
        }

        try {
            const Result result = ctrl->recordTestResults(sampleBarcode, resultDTOs);
            if (result.isOK()) {
                utils.printEmptyLine();
                utils.printLine(L"Test results recorded successfully!");
                const optional<TestForAnalysisDTO> updated = ctrl->getTestBySampleBarcode(sampleBarcode);
                if (updated.has_value()) {
                    displayTestDetails(updated.value());
                    if (updated.value().analysisComplete) {
                        utils.printLine(
                            L"Chemical analysis is now COMPLETE - test is eligible for Specialist Doctor diagnosis (US60)."
                        );
                    }
                }
                utils.readEnterToContinue();
                exit = true;
            } else {
                utils.printLine(L"Error: " + result.getMessage());
                exit = !utils.readBoolean(L"Do you want to retry?");
            }
        } catch (const invalid_argument &e) {
            string msg = "Error: ";
            msg.append(e.what());
            utils.printLine(msg);
            exit = !utils.readBoolean(L"Do you want to retry?");
        }
    } while (!exit);

    return 0;
}
