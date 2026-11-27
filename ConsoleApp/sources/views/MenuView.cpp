#include "views/MenuView.h"

MenuView::MenuView() : BaseView() {
    this->cancelMenuMsg = L"Return to previous";
}

int MenuView::renderBody() {
    bool exit = false;
    do {
        optional<int> userOption = this->utils.doSelection(L"Select your option", menuOptions, true, cancelMenuMsg);
        if (!wcin) {
            break;
        }
        if (userOption.has_value()) {
            int option = userOption.value() + 1;
            if (option == 0) {
                exit = true;
            } else {
                int result = processMenuOption(option);
                if (result < 0) {
                    utils.printLine(L"Selected option is not developed yet.");
                    utils.readEnterToContinue();
                }
                this->renderHeader();
            }
        }
    } while (!exit);

    return 0;
}
