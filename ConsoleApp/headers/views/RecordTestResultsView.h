#ifndef LETI_ESOFT_26_27_B6_RECORDTESTRESULTSVIEW_H
#define LETI_ESOFT_26_27_B6_RECORDTESTRESULTSVIEW_H

#include <memory>
#include "controllers/ui/RecordTestResultsController.h"
#include "views/BaseView.h"

class RecordTestResultsView : public BaseView {
private:
    unique_ptr<RecordTestResultsController> ctrl;

    void displayTestDetails(const TestForAnalysisDTO &testDTO);

protected:
    int renderBody() override;

public:
    RecordTestResultsView();
    ~RecordTestResultsView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_RECORDTESTRESULTSVIEW_H
