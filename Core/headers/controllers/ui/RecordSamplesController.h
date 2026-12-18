#ifndef LETI_ESOFT_26_27_B6_RECORDSAMPLESCONTROLLER_H
#define LETI_ESOFT_26_27_B6_RECORDSAMPLESCONTROLLER_H

#include <list>
#include <memory>
#include <string>
#include "controllers/ui/AuthController.h"
#include "domain/dto/EligibleRegisteredTestDTO.h"
#include "domain/services/RegisteredTestService.h"
#include "domain/shared/Result.h"

using namespace std;

class RecordSamplesController : public AuthController {
private:
    shared_ptr<RegisteredTestService> testService;

public:
    explicit RecordSamplesController(const wstring &userToken);

    list<EligibleRegisteredTestDTO> getEligibleTests();
    Result recordSamples(const wstring &testId, int numberOfSamples);
};

#endif // LETI_ESOFT_26_27_B6_RECORDSAMPLESCONTROLLER_H
