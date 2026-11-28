#ifndef LETI_ESOFT_26_27_B6_MEMORYCLINICALANALYSISLABORATORYREPOSITORY_H
#define LETI_ESOFT_26_27_B6_MEMORYCLINICALANALYSISLABORATORYREPOSITORY_H

#include <memory>
#include <optional>
#include <string>
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/repositories/ClinicalAnalysisLaboratoryRepository.h"
#include "infrastructure/memory/MemoryRepository.h"

using namespace std;

class MemoryClinicalAnalysisLaboratoryRepository
    : public ClinicalAnalysisLaboratoryRepository,
      public MemoryRepository<ClinicalAnalysisLaboratory, ClinicalAnalysisLaboratoryId> {
public:
    MemoryClinicalAnalysisLaboratoryRepository() = default;
    ~MemoryClinicalAnalysisLaboratoryRepository() override = default;

    using MemoryRepository<ClinicalAnalysisLaboratory, ClinicalAnalysisLaboratoryId>::getById;

    Result save(shared_ptr<ClinicalAnalysisLaboratory> obj) override;

    optional<shared_ptr<ClinicalAnalysisLaboratory>> getById(const wstring &code) override;

    optional<shared_ptr<ClinicalAnalysisLaboratory>> getByPhoneNumber(const wstring &phoneNumber) override;

    optional<shared_ptr<ClinicalAnalysisLaboratory>> getByEmail(const wstring &email) override;
};

#endif // LETI_ESOFT_26_27_B6_MEMORYCLINICALANALYSISLABORATORYREPOSITORY_H
