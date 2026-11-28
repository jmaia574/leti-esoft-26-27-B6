#ifndef LETI_ESOFT_26_27_B6_UPDATECLIENTDATAVIEW_H
#define LETI_ESOFT_26_27_B6_UPDATECLIENTDATAVIEW_H

#include <memory>
#include <string>

#include "controllers/ui/UpdateClientDataController.h"
#include "views/BaseAuthView.h"

using namespace std;

class UpdateClientDataView : public BaseAuthView {
private:
    unique_ptr<UpdateClientDataController> ctrl;

protected:
    int renderBody() override;

public:
    explicit UpdateClientDataView(const wstring &userToken);

    ~UpdateClientDataView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_UPDATECLIENTDATAVIEW_H