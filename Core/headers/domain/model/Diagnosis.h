#ifndef LETI_ESOFT_26_27_B6_DIAGNOSIS_H
#define LETI_ESOFT_26_27_B6_DIAGNOSIS_H

#include <string>

using namespace std;

class Diagnosis {
private:
    wstring description;

    void validate(const wstring &description) const;

public:
    explicit Diagnosis(const wstring &description);

    const wstring &getDescription() const;

    static bool isValidDescription(const wstring &description);
};

#endif // LETI_ESOFT_26_27_B6_DIAGNOSIS_H