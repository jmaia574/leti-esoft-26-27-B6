#ifndef LETI_ESOFT_26_27_B6_VIEWTESTHISTORYVIEW_H
#define LETI_ESOFT_26_27_B6_VIEWTESTHISTORYVIEW_H

#include <memory>
#include <string>
#include "controllers/ui/ViewTestHistoryController.h"
#include "views/BaseView.h"

using namespace std;

class ViewTestHistoryView : public BaseView {
private:
    wstring citizenCardNumber;
    unique_ptr<ViewTestHistoryController> ctrl;

protected:
    int renderBody() override;

public:
    explicit ViewTestHistoryView(const wstring &citizenCardNumber);
    ~ViewTestHistoryView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_VIEWTESTHISTORYVIEW_H
