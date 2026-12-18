#ifndef LETI_ESOFT_26_27_B6_REGISTERCLIENTVIEW_H
#define LETI_ESOFT_26_27_B6_REGISTERCLIENTVIEW_H

#include <memory>
#include "controllers/ui/RegisterClientController.h"
#include "views/BaseView.h"

class RegisterClientView : public BaseView {
private:
    unique_ptr<RegisterClientController> ctrl;

protected:
    int renderBody() override;

public:
    RegisterClientView();
    ~RegisterClientView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_REGISTERCLIENTVIEW_H
