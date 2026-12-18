#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTESTSERVICE_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTESTSERVICE_H

#include <list>
#include <memory>
#include <string>
#include "domain/dto/RegisteredTestDTO.h"
#include "domain/services/BarcodeGenerator.h"
#include "domain/repositories/ClientRepository.h"
#include "domain/repositories/ClinicalAnalysisLaboratoryRepository.h"
#include "domain/repositories/TestTypeRepository.h"
#include "domain/repositories/RegisteredTestRepository.h"

using namespace std;

class RegisteredTestService {
private:
    shared_ptr<ClientRepository> clientRepo;
    shared_ptr<ClinicalAnalysisLaboratoryRepository> labRepo;
    shared_ptr<TestTypeRepository> testTypeRepo;
    shared_ptr<RegisteredTestRepository> testRepo;
    shared_ptr<BarcodeGenerator> barcodeGenerator;

    list<shared_ptr<TestTypeParameter>> resolveParameters(
        const list<shared_ptr<TestTypeParameter>> &testTypeParameters,
        const list<wstring> &parameterIDs
    );

    bool validateDates(const wstring &prescriptionDate,
                       const wstring &sampleCollectionDate);

    wstring generateTestId();

    list<shared_ptr<RegisteredTest>> filterCompleted(
        const list<shared_ptr<RegisteredTest>> &tests
    ) const;

    list<shared_ptr<RegisteredTest>> sortByCollectionDateDesc(
        list<shared_ptr<RegisteredTest>> tests
    ) const;

public:
    RegisteredTestService(
        shared_ptr<ClientRepository> clientRepo,
        shared_ptr<ClinicalAnalysisLaboratoryRepository> labRepo,
        shared_ptr<TestTypeRepository> testTypeRepo,
        shared_ptr<RegisteredTestRepository> testRepo,
        shared_ptr<BarcodeGenerator> barcodeGenerator
    );

    virtual ~RegisteredTestService() = default;

    virtual shared_ptr<RegisteredTest> create(const RegisteredTestDTO &dto);
    virtual Result save(shared_ptr<RegisteredTest> test);

    virtual list<shared_ptr<RegisteredTest>> getEligibleTests(
        const wstring &laboratoryCode
    );

    virtual Result recordSamples(const wstring &testId,
                                 int numberOfSamples,
                                 const wstring &employeeId,
                                 const wstring &laboratoryCode);
    virtual list<shared_ptr<RegisteredTest>> getCompletedTestsByClient(
        const wstring &citizenCardNumber
    );

    virtual shared_ptr<RegisteredTest> getCompletedTestById(
        const wstring &citizenCardNumber,
        const wstring &testId
    );
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTESTSERVICE_H
