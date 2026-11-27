#ifndef LETI_ESOFT_26_27_B6_BASEVIEW_H
#define LETI_ESOFT_26_27_B6_BASEVIEW_H

#include <string>
#include <vector>
#include "views/Utils.h"

using namespace std;

class BaseView {
protected:
    Utils utils;
    vector<wstring> headers;

    void renderHeader();

    virtual int renderBody() = 0;

public:
    BaseView();
    virtual ~BaseView() = default;

    int show();
};

#endif // LETI_ESOFT_26_27_B6_BASEVIEW_H
