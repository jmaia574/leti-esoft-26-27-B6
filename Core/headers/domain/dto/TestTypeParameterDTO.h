#ifndef LETI_ESOFT_26_27_B6_TESTTYPEPARAMETERDTO_H
#define LETI_ESOFT_26_27_B6_TESTTYPEPARAMETERDTO_H

#include <string>

using namespace std;

class TestTypeParameterDTO {
public:
    wstring parameterID;
    wstring name;

    TestTypeParameterDTO() = default;

    TestTypeParameterDTO(const wstring &parameterID,
                         const wstring &name)
        : parameterID(parameterID),
          name(name) {
    }
};

#endif // LETI_ESOFT_26_27_B6_TESTTYPEPARAMETERDTO_H