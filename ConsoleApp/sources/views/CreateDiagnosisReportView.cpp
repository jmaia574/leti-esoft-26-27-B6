#include "views/CreateDiagnosisReportView.h"

#include <list>
#include <optional>
#include <vector>
#include "domain/dto/ReportDTO.h"
#include "domain/dto/TestForDiagnosisDTO.h"
#include "domain/shared/StringUtils.h"

using namespace std;

CreateDiagnosisReportView::CreateDiagnosisReportView() : BaseView() {
    this->headers = {
        L"===== US60 - MAKE DIAGNOSIS AND WRITE REPORT ====="
    };
    this->ctrl = make_unique<CreateDiagnosisReportController>();
}

int CreateDiagnosisReportView::renderBody() {
    const list<TestForDiagnosisDTO> pendingList = ctrl->getTestsPendingDiagnosis();

    if (pendingList.empty()) {
        utils.printLine(
            L"No tests with chemical analysis results are currently pending diagnosis."
        );
        utils.readEnterToContinue();
        return 0;
    }

    vector<TestForDiagnosisDTO> pendingTests(pendingList.begin(), pendingList.end());
    vector<wstring> options;
    options.reserve(pendingTests.size());

    for (const TestForDiagnosisDTO &test : pendingTests) {
        options.push_back(
            test.testId +
            L" | Client: " + test.clientName +
            L" (CC: " + test.clientCitizenCardNumber +
            L", TIF: " + test.clientTaxIdentificationNumber + L")" +
            L" | Lab: " + test.laboratoryCode +
            L" | Type: " + test.testTypeCode +
            L" | Collected: " + test.sampleCollectionDate
        );
    }

    const optional<int> selectedIndex = utils.doSelection(
        L"Select a test pending diagnosis:",
        options,
        true,
        L"Cancel"
    );

    if (!wcin || !selectedIndex.has_value() || selectedIndex.value() < 0) {
        return 0;
    }

    const wstring selectedTestId = pendingTests[selectedIndex.value()].testId;
    const optional<TestForDiagnosisDTO> detailsOpt = ctrl->getTestDetails(selectedTestId);

    if (!detailsOpt.has_value()) {
        utils.printLine(
            L"Error: The selected test is no longer available for diagnosis."
        );
        utils.readEnterToContinue();
        return 0;
    }

    const TestForDiagnosisDTO details = detailsOpt.value();

    bool exit = false;
    do {
        utils.printEmptyLine();
        utils.printLine(L"Test Details:");
        utils.printLine(L"\tTest ID: " + details.testId);
        utils.printLine(L"\tClient: " + details.clientName);
        utils.printLine(L"\tCitizen Card Number: " + details.clientCitizenCardNumber);
        utils.printLine(L"\tTax Identification Number (TIF): " + details.clientTaxIdentificationNumber);
        utils.printLine(L"\tLaboratory: " + details.laboratoryCode);
        utils.printLine(L"\tTest Type: " + details.testTypeCode);
        utils.printLine(L"\tPrescription Date: " + details.dateOfPrescription);
        utils.printLine(L"\tSample Collection Date: " + details.sampleCollectionDate);
        utils.printEmptyLine();
        utils.printLine(L"Chemical Analysis Results:");

        for (const wstring &resultLine : details.parameterResults) {
            utils.printLine(L"\t- " + resultLine);
        }

        utils.printEmptyLine();

        const wstring diagnosis = StringUtils::trim(
            utils.readLine(L"Diagnosis (1-1000 chars)")
        );
        if (!wcin) {
            return 0;
        }

        const wstring reportText = StringUtils::trim(
            utils.readLine(L"Report Text (1-2000 chars)")
        );
        if (!wcin) {
            return 0;
        }

        const ReportDTO reportDto(details.testId, diagnosis, reportText);
        const Result result = ctrl->createDiagnosisAndReport(reportDto);

        if (result.isOK()) {
            utils.printEmptyLine();
            utils.printLine(L"Diagnosis and report recorded successfully!");
            utils.printLine(
                L"The client has been notified (SMS / e-mail) that the test results "
                L"and medical report are now available."
            );
            utils.readEnterToContinue();
            exit = true;
        } else {
            utils.printEmptyLine();
            utils.printLine(L"Error: " + result.getMessage());
            exit = !utils.readBoolean(L"Do you want to retry?");
        }
    } while (!exit);

    return 0;
}