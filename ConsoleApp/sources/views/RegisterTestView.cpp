#include "views/RegisterTestView.h"
#include "controllers/ui/RegisterTestController.h"
#include "domain/shared/StringUtils.h"
#include <stdexcept>

RegisterTestView::RegisterTestView(const wstring &userToken)
    : BaseAuthView(userToken) {
    this->headers = {L"===== US21 - REGISTER TEST ====="};
}

int RegisterTestView::renderBody() {
    RegisterTestController ctrl(userToken);

    while (wcin) {
        try {
            const wstring citizenCardNumber = StringUtils::trim(
                utils.readNonEmptyLine(L"Client Citizen Card Number"));
            if (!wcin) return 0;

            if (!ctrl.identifyClient(citizenCardNumber)) {
                utils.printLine(L"Client not found. Register the client first (US20).");
                if (utils.readBoolean(L"Do you want to try another client?")) continue;
                return 0;
            }

            const auto laboratories = ctrl.getLaboratories();
            if (laboratories.empty()) {
                utils.printLine(L"No registered laboratories are available.");
                return 0;
            }
            const vector<ClinicalAnalysisLaboratoryDTO> labs(laboratories.begin(), laboratories.end());
            vector<wstring> labOptions;
            for (const auto &lab : labs) {
                labOptions.push_back(lab.code + L" - " + lab.address);
            }
            const auto labIndex = utils.doSelection(L"Select a laboratory:", labOptions, true, L"Cancel registration");
            if (!wcin || !labIndex || *labIndex < 0) return 0;
            const auto &lab = labs.at(*labIndex);

            const auto testTypes = ctrl.getTestTypes();
            if (testTypes.empty()) {
                utils.printLine(L"No registered test types are available.");
                return 0;
            }
            const vector<TestTypeDTO> types(testTypes.begin(), testTypes.end());
            vector<wstring> typeOptions;
            for (const auto &type : types) {
                typeOptions.push_back(type.internalCode + L" - " + type.nhsCode + L" - " + type.collectionMethodDescription);
            }
            const auto typeIndex = utils.doSelection(L"Select a test type:", typeOptions, true, L"Cancel registration");
            if (!wcin || !typeIndex || *typeIndex < 0) return 0;
            const auto &type = types.at(*typeIndex);

            const auto parameters = ctrl.getParameters(type.internalCode);
            if (parameters.empty()) {
                utils.printLine(L"The selected test type has no associated parameters.");
                if (utils.readBoolean(L"Do you want to change the registration data?")) continue;
                return 0;
            }
            vector<TestTypeParameterDTO> available(parameters.begin(), parameters.end());
            list<wstring> parameterIDs;
            vector<wstring> selectedDescriptions;
            while (!available.empty()) {
                vector<wstring> options;
                for (const auto &parameter : available) {
                    options.push_back(parameter.parameterID + L" - " + parameter.name);
                }
                const auto index = utils.doSelection(L"Select a prescribed parameter:", options, true,
                    parameterIDs.empty() ? L"Cancel registration" : L"Finish parameter selection");
                if (!wcin || !index) return 0;
                if (*index < 0) {
                    if (parameterIDs.empty()) return 0;
                    break;
                }
                parameterIDs.push_back(available.at(*index).parameterID);
                selectedDescriptions.push_back(options.at(*index));
                available.erase(available.begin() + *index);
            }

            const wstring prescriptionDate = StringUtils::trim(
                utils.readNonEmptyLine(L"Prescription date (YYYY-MM-DD)"));
            if (!wcin) return 0;
            const wstring sampleCollectionDate = StringUtils::trim(
                utils.readNonEmptyLine(L"Sample collection date (YYYY-MM-DD)"));
            if (!wcin) return 0;

            const RegisteredTestDTO dto(citizenCardNumber, lab.code, type.internalCode,
                                        parameterIDs, prescriptionDate, sampleCollectionDate);
            if (!ctrl.createTest(dto)) {
                utils.printLine(L"Invalid test registration data. Check the selected values and dates.");
                if (utils.readBoolean(L"Do you want to change the registration data?")) continue;
                return 0;
            }

            utils.printEmptyLine();
            utils.printLine(L"Test registration details:");
            utils.printLine(L"\tCitizen Card Number: " + dto.citizenCardNumber);
            utils.printLine(L"\tLaboratory: " + labOptions.at(*labIndex));
            utils.printLine(L"\tTest type: " + typeOptions.at(*typeIndex));
            utils.printLine(L"\tPrescribed parameters:");
            for (const auto &description : selectedDescriptions) {
                utils.printLine(L"\t\t" + description);
            }
            utils.printLine(L"\tPrescription date: " + dto.prescriptionDate);
            utils.printLine(L"\tSample collection date: " + dto.sampleCollectionDate);

            const bool confirmed = utils.readBoolean(L"Do you confirm the test details?");
            if (!wcin) return 0;
            if (!confirmed) {
                utils.printLine(L"The test has not been registered.");
                if (utils.readBoolean(L"Do you want to modify the registration data?")) continue;
                utils.printLine(L"Operation cancelled!");
                return 0;
            }

            const Result result = ctrl.saveCreatedTest();
            if (result.isOK()) {
                utils.printLine(L"Test registered successfully!");
                utils.readEnterToContinue();
                return 0;
            }
            utils.printLine(L"Error: " + result.getMessage());
            if (!utils.readBoolean(L"Do you want to retry?")) return 0;
        } catch (const invalid_argument &e) {
            utils.printLine(string("Error: ") + e.what());
            if (!wcin || !utils.readBoolean(L"Do you want to retry?")) return 0;
        }
    }
    return 0;
}
