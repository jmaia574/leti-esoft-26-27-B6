#ifndef LETI_ESOFT_26_27_B6_UPDATECLIENTDATAVIEW_H
#define LETI_ESOFT_26_27_B6_UPDATECLIENTDATAVIEW_H

#include <memory>
#include <string>

#include "controllers/ui/UpdateClientDataController.h"
#include "views/BaseView.h"

using namespace std;

class UpdateClientDataView : public BaseView {
private:
    wstring citizenCardNumber;
    unique_ptr<UpdateClientDataController> ctrl;

protected:
    int renderBody() override;

public:
    explicit UpdateClientDataView(const wstring &citizenCardNumber);

    ~UpdateClientDataView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_UPDATECLIENTDATAVIEW_H