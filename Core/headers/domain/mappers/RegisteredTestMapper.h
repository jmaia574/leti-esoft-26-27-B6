#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTESTMAPPER_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTESTMAPPER_H

#include <list>
#include <memory>
#include <string>
#include "domain/dto/RegisteredTestDTO.h"
#include "domain/dto/EligibleRegisteredTestDTO.h"
#include "domain/dto/TestResultDTO.h"
#include "domain/dto/TestSummaryDTO.h"
#include "domain/model/RegisteredTest.h"

using namespace std;

class RegisteredTestMapper {
public:
    static shared_ptr<RegisteredTest> toModel(
        const wstring &testId,
        const RegisteredTestDTO &dto,
        const shared_ptr<Client> &client,
        const shared_ptr<ClinicalAnalysisLaboratory> &laboratory,
        const shared_ptr<TestType> &testType,
        const list<shared_ptr<TestTypeParameter>> &selectedParameters
    );

    static EligibleRegisteredTestDTO toDTO(
        const shared_ptr<RegisteredTest> &test
    );

    static list<TestSummaryDTO> toSummaryDTO(
        const list<shared_ptr<RegisteredTest>> &tests
    );

    static TestResultDTO toResultDTO(
        const shared_ptr<RegisteredTest> &test
    );
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTESTMAPPER_H
