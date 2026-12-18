#ifndef LETI_ESOFT_26_27_B6_RECORDSAMPLESVIEW_H
#define LETI_ESOFT_26_27_B6_RECORDSAMPLESVIEW_H

#include "views/BaseAuthView.h"

class RecordSamplesView : public BaseAuthView {
protected:
    int renderBody() override;

public:
    explicit RecordSamplesView(const wstring &userToken);
    ~RecordSamplesView() override = default;
};

#endif // LETI_ESOFT_26_27_B6_RECORDSAMPLESVIEW_H
