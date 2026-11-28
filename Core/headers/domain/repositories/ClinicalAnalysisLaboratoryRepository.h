#ifndef LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYREPOSITORY_H
#define LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYREPOSITORY_H

#include <memory>
#include <optional>
#include <string>
#include "domain/repositories/Repository.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/ClinicalAnalysisLaboratoryId.h"

using namespace std;

class ClinicalAnalysisLaboratoryRepository
    : virtual public Repository<ClinicalAnalysisLaboratory, ClinicalAnalysisLaboratoryId> {
public:
    ~ClinicalAnalysisLaboratoryRepository() override = default;

    using Repository<ClinicalAnalysisLaboratory, ClinicalAnalysisLaboratoryId>::getById;

    virtual optional<shared_ptr<ClinicalAnalysisLaboratory>> getById(const wstring &code) = 0;

    virtual optional<shared_ptr<ClinicalAnalysisLaboratory>> getByPhoneNumber(const wstring &phoneNumber) = 0;

    virtual optional<shared_ptr<ClinicalAnalysisLaboratory>> getByEmail(const wstring &email) = 0;
};

#endif // LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYREPOSITORY_H
