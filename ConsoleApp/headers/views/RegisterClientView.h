#ifndef LETI_ESOFT_26_27_B6_REGISTERCLIENTVIEW_H
#define LETI_ESOFT_26_27_B6_REGISTERCLIENTVIEW_H

#include <memory>
#include <string>
#include "controllers/ui/RegisterClientController.h"
#include "views/BaseAuthView.h"

class RegisterClientView : public BaseAuthView {
private:
    unique_ptr<RegisterClientController> ctrl;

protected:
    int renderBody() override;

public:
    explicit RegisterClientView(const wstring &userToken);
    ~RegisterClientView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_REGISTERCLIENTVIEW_H
