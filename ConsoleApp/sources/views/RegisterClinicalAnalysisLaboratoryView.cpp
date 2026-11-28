#include "views/RegisterClinicalAnalysisLaboratoryView.h"

#include <stdexcept>
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"

RegisterClinicalAnalysisLaboratoryView::RegisterClinicalAnalysisLaboratoryView(const wstring &userToken)
    : BaseAuthView(userToken) {
    this->headers = {L"===== US14 - REGISTER CLINICAL ANALYSIS LABORATORY ====="};
    this->ctrl = make_unique<RegisterClinicalAnalysisLaboratoryController>(userToken);
}

int RegisterClinicalAnalysisLaboratoryView::renderBody() {
    bool exit = false;
    do {
        const wstring code = utils.readNonEmptyLine(L"Code (5 alphanumeric characters)");
        const wstring address = utils.readNonEmptyLine(L"Address");
        const wstring phoneNumber = utils.readNonEmptyLine(L"Phone Number (up to 15 digits)");
        const wstring email = utils.readNonEmptyLine(L"E-mail Address");
        const wstring openingHour = utils.readNonEmptyLine(L"Opening Hour (HH:MM)");
        const wstring closingHour = utils.readNonEmptyLine(L"Closing Hour (HH:MM)");

        if (!wcin) {
            return 0;
        }

        const ClinicalAnalysisLaboratoryDTO dto(
                code,
                address,
                phoneNumber,
                email,
                openingHour,
                closingHour
        );

        try {
            const Result result = ctrl->registerLaboratory(dto);
            if (result.isOK()) {
                utils.printLine(L"Clinical analysis laboratory registered successfully!");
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
