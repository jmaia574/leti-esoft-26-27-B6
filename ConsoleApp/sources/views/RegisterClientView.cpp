#include "views/RegisterClientView.h"

#include <stdexcept>
#include "domain/dto/ClientDTO.h"
#include "domain/shared/StringUtils.h"

RegisterClientView::RegisterClientView(const wstring &userToken) : BaseAuthView(userToken) {
    this->headers = {L"===== US20 - REGISTER CLIENT ====="};
    this->ctrl = make_unique<RegisterClientController>(userToken);
}

int RegisterClientView::renderBody() {
    bool exit = false;
    do {
        const wstring name = utils.readNonEmptyLine(L"Client Name");
        const wstring citizenCardNumber = utils.readNonEmptyLine(L"Citizen Card Number (8-16 digits)");
        const wstring nhsNumber = utils.readNonEmptyLine(L"NHS Number (10 digits)");
        const wstring birthDate = utils.readNonEmptyLine(L"Date of Birth (YYYY-MM-DD)");
        const wstring sex = utils.readLine(L"Sex (Optional: Male / Female / Other, press Enter to skip)");
        const wstring tif = utils.readNonEmptyLine(L"Tax Identification Number / TIF (9-10 digits)");
        const wstring phoneNumber = utils.readNonEmptyLine(L"Phone Number (9-15 digits)");
        const wstring email = utils.readNonEmptyLine(L"E-mail Address");

        if (!wcin) {
            return 0;
        }

        const ClientDTO dto(name, citizenCardNumber, nhsNumber, birthDate, sex, tif, phoneNumber, email);

        try {
            ctrl->createClient(dto);

            utils.printEmptyLine();
            utils.printLine(L"Registering Client with the following data:");
            utils.printLine(L"\tName: " + StringUtils::trim(dto.name));
            utils.printLine(L"\tCitizen Card Number: " + StringUtils::trim(dto.citizenCardNumber));
            utils.printLine(L"\tNHS Number: " + StringUtils::trim(dto.nhsNumber));
            utils.printLine(L"\tDate of Birth: " + StringUtils::trim(dto.birthDate));
            utils.printLine(L"\tSex: " + (StringUtils::trim(dto.sex).empty() ? L"(not provided)" : StringUtils::trim(dto.sex)));
            utils.printLine(L"\tTax Identification Number (TIF): " + StringUtils::trim(dto.taxIdentificationNumber));
            utils.printLine(L"\tPhone Number: " + StringUtils::trim(dto.phoneNumber));
            utils.printLine(L"\tE-mail Address: " + StringUtils::trim(dto.email));

            bool confirmed = utils.readBoolean(L"Do you confirm?");
            if (confirmed) {
                Result result = ctrl->saveCreatedClient();
                if (result.isOK()) {
                    utils.printLine(L"Client registered successfully!");
                    utils.readEnterToContinue();
                    exit = true;
                } else {
                    utils.printLine(L"Error: " + result.getMessage());
                    exit = !utils.readBoolean(L"Do you want to retry?");
                }
            } else {
                utils.printLine(L"Operation cancelled!");
                exit = true;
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
