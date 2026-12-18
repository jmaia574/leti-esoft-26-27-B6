#ifndef LETI_ESOFT_26_27_B6_BARCODEGENERATOR_H
#define LETI_ESOFT_26_27_B6_BARCODEGENERATOR_H

#include <string>

class BarcodeGenerator {
public:
    virtual ~BarcodeGenerator() = default;

    virtual std::wstring generateBarcode() = 0;
};

#endif // LETI_ESOFT_26_27_B6_BARCODEGENERATOR_H
