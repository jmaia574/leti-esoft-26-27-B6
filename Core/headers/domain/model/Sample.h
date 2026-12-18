#ifndef LETI_ESOFT_26_27_B6_SAMPLE_H
#define LETI_ESOFT_26_27_B6_SAMPLE_H

#include <string>

using namespace std;

class Sample {
private:
    wstring barcode;

    void validate(const wstring &barcode) const;

public:
    explicit Sample(const wstring &barcode);

    const wstring &getBarcode() const;

    bool hasBarcode(const wstring &barcode) const;

    static bool isValidBarcode(const wstring &barcode);
};

#endif // LETI_ESOFT_26_27_B6_SAMPLE_H
