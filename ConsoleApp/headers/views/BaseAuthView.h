#ifndef LETI_ESOFT_26_27_B6_BASEAUTHVIEW_H
#define LETI_ESOFT_26_27_B6_BASEAUTHVIEW_H

#include <string>
#include "views/BaseView.h"

class BaseAuthView : public BaseView {
protected:
    wstring userToken;

    int renderBody() override = 0;

public:
    explicit BaseAuthView(const wstring &userToken);
    ~BaseAuthView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_BASEAUTHVIEW_H
