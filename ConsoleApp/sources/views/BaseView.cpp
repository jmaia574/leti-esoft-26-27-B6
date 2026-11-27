#include "views/BaseView.h"

#include <locale>
#include <stdexcept>

BaseView::BaseView() {
    try {
        locale::global(locale(""));
        wcout.imbue(locale());
    } catch (const runtime_error &) {
        // Fallback cleanly when system locale cannot be initialized on Windows MinGW
    }
}

void BaseView::renderHeader() {
    this->utils.printEmptyLine();
    this->utils.printLines(headers);
    this->utils.printEmptyLine();
}

int BaseView::show() {
    this->renderHeader();
    this->renderBody();
    return 0;
}
