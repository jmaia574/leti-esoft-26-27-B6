#ifndef LETI_ESOFT_26_27_B6_REGISTERTESTVIEW_H
#define LETI_ESOFT_26_27_B6_REGISTERTESTVIEW_H

#include "views/BaseAuthView.h"

class RegisterTestView : public BaseAuthView {
protected:
    int renderBody() override;

public:
    explicit RegisterTestView(const wstring &userToken);
    ~RegisterTestView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_REGISTERTESTVIEW_H
