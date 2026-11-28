#ifndef LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYSERVICE_H
#define LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYSERVICE_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/repositories/ClinicalAnalysisLaboratoryRepository.h"
#include "domain/shared/Result.h"

using namespace std;

class ClinicalAnalysisLaboratoryService {
private:
    shared_ptr<ClinicalAnalysisLaboratoryRepository> repo;

    Result validate(const shared_ptr<ClinicalAnalysisLaboratory> &obj);

public:
    explicit ClinicalAnalysisLaboratoryService(shared_ptr<ClinicalAnalysisLaboratoryRepository> repo);
    virtual ~ClinicalAnalysisLaboratoryService() = default;

    // US14 - Register Clinical Analysis Laboratory
    virtual shared_ptr<ClinicalAnalysisLaboratory> create(const ClinicalAnalysisLaboratoryDTO &dto);
    virtual Result addOrUpdate(shared_ptr<ClinicalAnalysisLaboratory> obj);

    // Shared queries
    virtual optional<shared_ptr<ClinicalAnalysisLaboratory>> getByCode(const wstring &code);
    virtual list<shared_ptr<ClinicalAnalysisLaboratory>> getAll();
};

#endif // LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYSERVICE_H
