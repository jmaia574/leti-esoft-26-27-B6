#ifndef LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYVIEW_H
#define LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYVIEW_H

#include <memory>
#include <string>
#include "controllers/ui/RegisterClinicalAnalysisLaboratoryController.h"
#include "views/BaseAuthView.h"

class RegisterClinicalAnalysisLaboratoryView : public BaseAuthView {
private:
    unique_ptr<RegisterClinicalAnalysisLaboratoryController> ctrl;

protected:
    int renderBody() override;

public:
    explicit RegisterClinicalAnalysisLaboratoryView(const wstring &userToken);
    ~RegisterClinicalAnalysisLaboratoryView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_REGISTERCLINICALANALYSISLABORATORYVIEW_H
