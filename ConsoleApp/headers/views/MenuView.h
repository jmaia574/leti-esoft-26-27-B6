#ifndef LETI_ESOFT_26_27_B6_MENUVIEW_H
#define LETI_ESOFT_26_27_B6_MENUVIEW_H

#include <string>
#include <vector>
#include "views/BaseView.h"

class MenuView : public BaseView {
protected:
    vector<wstring> menuOptions;
    wstring cancelMenuMsg;

    int renderBody() override;

    virtual int processMenuOption(int option) = 0;

public:
    MenuView();
    ~MenuView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_MENUVIEW_H
