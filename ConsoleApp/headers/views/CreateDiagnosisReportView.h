#ifndef LETI_ESOFT_26_27_B6_CREATEDIAGNOSISREPORTVIEW_H
#define LETI_ESOFT_26_27_B6_CREATEDIAGNOSISREPORTVIEW_H

#include <memory>
#include "controllers/ui/CreateDiagnosisReportController.h"
#include "views/BaseView.h"

using namespace std;

class CreateDiagnosisReportView : public BaseView {
private:
    unique_ptr<CreateDiagnosisReportController> ctrl;

protected:
    int renderBody() override;

public:
    CreateDiagnosisReportView();
    ~CreateDiagnosisReportView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_CREATEDIAGNOSISREPORTVIEW_H