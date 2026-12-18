#ifndef LETI_ESOFT_26_27_B6_TESTTYPEDTO_H
#define LETI_ESOFT_26_27_B6_TESTTYPEDTO_H

#include <string>

using namespace std;

class TestTypeDTO {
public:
    wstring internalCode;
    wstring nhsCode;
    wstring collectionMethodDescription;

    TestTypeDTO() = default;

    TestTypeDTO(const wstring &internalCode,
                const wstring &nhsCode,
                const wstring &collectionMethodDescription)
        : internalCode(internalCode),
          nhsCode(nhsCode),
          collectionMethodDescription(collectionMethodDescription) {
    }
};

#endif // LETI_ESOFT_26_27_B6_TESTTYPEDTO_H