#ifndef LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYVIEW_H
#define LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYVIEW_H

#include <memory>
#include "controllers/ui/RegisterClinicalAnalysisLaboratoryController.h"
#include "views/BaseView.h"

class RegisterClinicalAnalysisLaboratoryView : public BaseView {
private:
    unique_ptr<RegisterClinicalAnalysisLaboratoryController> ctrl;

protected:
    int renderBody() override;

public:
    RegisterClinicalAnalysisLaboratoryView();
    ~RegisterClinicalAnalysisLaboratoryView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYVIEW_H
