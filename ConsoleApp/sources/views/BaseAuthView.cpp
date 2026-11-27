#include "views/BaseAuthView.h"

BaseAuthView::BaseAuthView(const wstring &userToken) : BaseView() {
    this->userToken = userToken;
}
