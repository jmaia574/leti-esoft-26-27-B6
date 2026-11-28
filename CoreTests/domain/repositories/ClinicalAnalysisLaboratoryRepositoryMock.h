#ifndef LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYREPOSITORYMOCK_H
#define LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYREPOSITORYMOCK_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/repositories/ClinicalAnalysisLaboratoryRepository.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

class ClinicalAnalysisLaboratoryRepositoryMock : public ClinicalAnalysisLaboratoryRepository {
public:
    MOCK_METHOD(optional<shared_ptr<ClinicalAnalysisLaboratory>>, getById, (const wstring &), (override));
    MOCK_METHOD(optional<shared_ptr<ClinicalAnalysisLaboratory>>,
                getById,
                (shared_ptr<ClinicalAnalysisLaboratoryId>),
                (override));
    MOCK_METHOD(optional<shared_ptr<ClinicalAnalysisLaboratory>>, getByPhoneNumber, (const wstring &), (override));
    MOCK_METHOD(optional<shared_ptr<ClinicalAnalysisLaboratory>>, getByEmail, (const wstring &), (override));
    MOCK_METHOD(Result, save, (shared_ptr<ClinicalAnalysisLaboratory>), (override));
    MOCK_METHOD(Result, remove, (shared_ptr<ClinicalAnalysisLaboratory>), (override));
    MOCK_METHOD(list<shared_ptr<ClinicalAnalysisLaboratory>>, getAll, (), (override));
    MOCK_METHOD(bool, isEmpty, (), (override));
    MOCK_METHOD(long, count, (), (override));
};

#endif // LETI_ESOFT_26_27_B6_CLINICALANALYSISLABORATORYREPOSITORYMOCK_H
