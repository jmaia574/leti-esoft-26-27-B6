#include "views/RegisterClientView.h"

#include <stdexcept>
#include "domain/dto/ClientDTO.h"

RegisterClientView::RegisterClientView() : BaseView() {
    this->headers = {L"===== US20 - REGISTER CLIENT ====="};
    this->ctrl = make_unique<RegisterClientController>();
}

int RegisterClientView::renderBody() {
    bool exit = false;
    do {
        const wstring name = utils.readNonEmptyLine(L"Client Name");
        const wstring citizenCardNumber = utils.readNonEmptyLine(L"Citizen Card Number (8-16 digits)");
        const wstring nhsNumber = utils.readNonEmptyLine(L"NHS Number (10 digits)");
        const wstring birthDate = utils.readNonEmptyLine(L"Date of Birth (YYYY-MM-DD)");
        const wstring sex = utils.readLine(L"Sex (Optional: Male / Female / Other / Prefer not to say, press Enter to skip)");
        const wstring tif = utils.readNonEmptyLine(L"Tax Identification Number / TIF (9-10 digits)");
        const wstring phoneNumber = utils.readNonEmptyLine(L"Phone Number (9-15 digits)");
        const wstring email = utils.readNonEmptyLine(L"E-mail Address");

        if (!wcin) {
            return 0;
        }

        const ClientDTO dto(name, citizenCardNumber, nhsNumber, birthDate, sex, tif, phoneNumber, email);

        try {
            const Result result = ctrl->registerClient(dto);
            if (result.isOK()) {
                utils.printLine(L"Client registered successfully!");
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
