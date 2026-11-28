#include "views/UpdateClientDataView.h"

#include "domain/dto/ClientDTO.h"
#include "domain/shared/StringUtils.h"

using namespace std;

// =====================================================
// US30 - Update Client Personal Data View
// =====================================================

UpdateClientDataView::UpdateClientDataView(
    const wstring &userToken
) : BaseAuthView(userToken) {

    this->headers = {
        L"===== US30 - UPDATE PERSONAL DATA ====="
    };

    this->ctrl =
        make_unique<UpdateClientDataController>(userToken);
}

// =====================================================
// Display and Update Personal Data
// =====================================================

int UpdateClientDataView::renderBody() {

    optional<ClientDTO> currentOpt =
        ctrl->getClientData();

    if (!currentOpt.has_value()) {
        utils.printLine(
            L"No registered client found for Citizen Card Number: "
            + this->userToken
        );

        utils.readEnterToContinue();
        return 0;
    }

    const ClientDTO current = currentOpt.value();

    bool exit = false;

    do {

        // =====================================================
        // Display Current Personal Data
        // =====================================================

        utils.printLine(L"Current Personal Data:");

        utils.printLine(
            L"\tCitizen Card Number (read-only): "
            + current.citizenCardNumber
        );

        utils.printLine(
            L"\tNHS Number (read-only): "
            + current.nhsNumber
        );

        utils.printLine(
            L"\tTax Identification Number / TIF (read-only): "
            + current.taxIdentificationNumber
        );

        utils.printLine(
            L"\tName: " + current.name
        );

        utils.printLine(
            L"\tDate of Birth: " + current.birthDate
        );

        utils.printLine(
            L"\tSex: "
            + (current.sex.empty()
                ? L"(not provided)"
                : current.sex)
        );

        utils.printLine(
            L"\tPhone Number: " + current.phoneNumber
        );

        utils.printLine(
            L"\tE-mail Address: " + current.email
        );

        utils.printEmptyLine();

        utils.printLine(
            L"Enter updated values "
            L"(press Enter to keep current value; "
            L"type '-' for Sex to clear):"
        );

        // =====================================================
        // Request Updated Values
        // =====================================================

        const wstring nameInput = StringUtils::trim(
            utils.readLine(
                L"New Name [" + current.name + L"]"
            )
        );

        const wstring birthDateInput = StringUtils::trim(
            utils.readLine(
                L"New Date of Birth (YYYY-MM-DD) ["
                + current.birthDate + L"]"
            )
        );

        const wstring sexInput = StringUtils::trim(
            utils.readLine(
                L"New Sex (Male/Female/Other, '-' to clear) ["
                + (current.sex.empty()
                    ? L"(not provided)"
                    : current.sex)
                + L"]"
            )
        );

        const wstring phoneInput = StringUtils::trim(
            utils.readLine(
                L"New Phone Number (9-15 digits) ["
                + current.phoneNumber + L"]"
            )
        );

        const wstring emailInput = StringUtils::trim(
            utils.readLine(
                L"New E-mail Address ["
                + current.email + L"]"
            )
        );

        if (!wcin) {
            return 0;
        }

        // =====================================================
        // Prepare Updated DTO
        // =====================================================

        ClientDTO updatedDto = current;

        if (!nameInput.empty()) {
            updatedDto.name = nameInput;
        }

        if (!birthDateInput.empty()) {
            updatedDto.birthDate = birthDateInput;
        }

        if (sexInput == L"-") {
            updatedDto.sex = L"";
        } else if (!sexInput.empty()) {
            updatedDto.sex = sexInput;
        }

        if (!phoneInput.empty()) {
            updatedDto.phoneNumber = phoneInput;
        }

        if (!emailInput.empty()) {
            updatedDto.email = emailInput;
        }

        // =====================================================
        // Display Confirmation Preview
        // =====================================================

        utils.printEmptyLine();

        utils.printLine(
            L"Updated Personal Data Preview:"
        );

        utils.printLine(
            L"\tCitizen Card Number: "
            + updatedDto.citizenCardNumber
        );

        utils.printLine(
            L"\tNHS Number: "
            + updatedDto.nhsNumber
        );

        utils.printLine(
            L"\tTax Identification Number (TIF): "
            + updatedDto.taxIdentificationNumber
        );

        utils.printLine(
            L"\tName: " + updatedDto.name
        );

        utils.printLine(
            L"\tDate of Birth: " + updatedDto.birthDate
        );

        utils.printLine(
            L"\tSex: "
            + (updatedDto.sex.empty()
                ? L"(not provided)"
                : updatedDto.sex)
        );

        utils.printLine(
            L"\tPhone Number: "
            + updatedDto.phoneNumber
        );

        utils.printLine(
            L"\tE-mail Address: "
            + updatedDto.email
        );

        // =====================================================
        // Confirm and Execute Update
        // =====================================================

        bool confirmed = utils.readBoolean(
            L"Do you confirm these changes?"
        );

        if (confirmed) {

            Result result =
                ctrl->updateClientData(updatedDto);

            if (result.isOK()) {

                utils.printLine(
                    L"Personal data updated successfully!"
                );

                utils.readEnterToContinue();

                exit = true;

            } else {

                utils.printLine(
                    L"Error: " + result.getMessage()
                );

                exit = !utils.readBoolean(
                    L"Do you want to retry?"
                );
            }

        } else {

            utils.printLine(
                L"Operation cancelled!"
            );

            exit = true;
        }

    } while (!exit);

    return 0;
}