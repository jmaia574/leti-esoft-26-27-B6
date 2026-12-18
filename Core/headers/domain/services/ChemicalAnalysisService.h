#ifndef LETI_ESOFT_26_27_B6_CHEMICALANALYSISSERVICE_H
#define LETI_ESOFT_26_27_B6_CHEMICALANALYSISSERVICE_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/dto/ParameterResultDTO.h"
#include "domain/dto/TestForAnalysisDTO.h"
#include "domain/model/RegisteredTest.h"
#include "domain/repositories/RegisteredTestRepository.h"
#include "domain/shared/Result.h"

using namespace std;

class ChemicalAnalysisService {
private:
    shared_ptr<RegisteredTestRepository> repo;

public:
    explicit ChemicalAnalysisService(shared_ptr<RegisteredTestRepository> repo);
    virtual ~ChemicalAnalysisService() = default;

    // US50 - Identify test by sample barcode (AC50-1)
    virtual optional<TestForAnalysisDTO> getTestBySampleBarcode(const wstring &sampleBarcode);

    // US50 - Record parameter results for the test associated with the sample barcode
    virtual Result recordTestResults(const wstring &sampleBarcode,
                                     const list<ParameterResultDTO> &results);

    // Supporting persistence helpers (for US21/US40 integration & ConsoleApp demo seeding)
    virtual Result registerTest(shared_ptr<RegisteredTest> test);
    virtual list<shared_ptr<RegisteredTest>> getAllTests();
};

#endif // LETI_ESOFT_26_27_B6_CHEMICALANALYSISSERVICE_H
