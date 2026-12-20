#ifndef LETI_ESOFT_26_27_B6_SAMPLE_H
#define LETI_ESOFT_26_27_B6_SAMPLE_H

#include <string>

class Sample {
private:
    std::wstring barcode;
    std::wstring employeeId;

public:
    Sample(const std::wstring &barcode, const std::wstring &employeeId);

    const std::wstring &getBarcode() const;
    const std::wstring &getEmployeeId() const;
    bool hasBarcode(const std::wstring &barcode) const;
};

#endif // LETI_ESOFT_26_27_B6_SAMPLE_H
