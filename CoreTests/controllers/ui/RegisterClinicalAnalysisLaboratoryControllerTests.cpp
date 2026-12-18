#include <memory>
#include <stdexcept>
#include "gtest/gtest.h"
#include "application/App.h"
#include "controllers/ui/RegisterClinicalAnalysisLaboratoryController.h"
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/services/ClinicalAnalysisLaboratoryService.h"
#include "infrastructure/memory/MemoryClinicalAnalysisLaboratoryRepository.h"

class RegisterClinicalAnalysisLaboratoryControllerFixture : public ::testing::Test {
protected:
    shared_ptr<MemoryClinicalAnalysisLaboratoryRepository> repo;
    shared_ptr<ClinicalAnalysisLaboratoryService> service;

    void SetUp() override {
        repo = make_shared<MemoryClinicalAnalysisLaboratoryRepository>();
        service = make_shared<ClinicalAnalysisLaboratoryService>(repo);
    }

    ClinicalAnalysisLaboratoryDTO validDto(const wstring &code = L"LAB01",
                                           const wstring &phone = L"02079460123",
                                           const wstring &email = L"info@londonlab.co.uk") {
        return ClinicalAnalysisLaboratoryDTO(
                code,
                L"123 Oxford Street",
                phone,
                email,
                L"08:00",
                L"18:00"
        );
    }
};

TEST_F(RegisterClinicalAnalysisLaboratoryControllerFixture, RegistersValidLaboratoriesThroughController) {
    RegisterClinicalAnalysisLaboratoryController ctrl(service);

    EXPECT_TRUE(ctrl.registerLaboratory(validDto(L"ab123", L"02079460123", L"lab1@uklabs.co.uk")).isOK());
    EXPECT_TRUE(ctrl.registerLaboratory(validDto(L"LAB02", L"02079460999", L"lab2@uklabs.co.uk")).isOK());
    EXPECT_EQ(repo->count(), 2);
}

TEST_F(RegisterClinicalAnalysisLaboratoryControllerFixture, RejectsInvalidDataAndDuplicatesLeavingStorageUnchanged) {
    RegisterClinicalAnalysisLaboratoryController ctrl(service);

    // Invalid input invariants rejected without persisting anything
    EXPECT_THROW(ctrl.registerLaboratory(validDto(L"BAD", L"02079460123", L"bad@uklabs.co.uk")), invalid_argument);
    EXPECT_THROW(ctrl.registerLaboratory(ClinicalAnalysisLaboratoryDTO(
            L"LAB01", L"123 Oxford Street", L"02079460123", L"bad@uklabs.co.uk", L"18:00", L"08:00")),
            invalid_argument);
    EXPECT_TRUE(repo->isEmpty());

    // Register initial valid laboratory
    ASSERT_TRUE(ctrl.registerLaboratory(validDto(L"ab123", L"02079460123", L"info@londonlab.co.uk")).isOK());

    // Duplicate Code (case-insensitive), Phone Number, and E-mail (case-insensitive)
    EXPECT_TRUE(ctrl.registerLaboratory(validDto(L"AB123", L"111111111", L"other@uklabs.co.uk")).isNOK());
    EXPECT_TRUE(ctrl.registerLaboratory(validDto(L"LAB02", L"02079460123", L"other2@uklabs.co.uk")).isNOK());
    EXPECT_TRUE(ctrl.registerLaboratory(validDto(L"LAB03", L"222222222", L"INFO@LONDONLAB.CO.UK")).isNOK());
    EXPECT_EQ(repo->count(), 1);
}

TEST_F(RegisterClinicalAnalysisLaboratoryControllerFixture, IntegratesWithAppSingletonAndRepositoryFactory) {
    RegisterClinicalAnalysisLaboratoryController ctrl;

    const wstring uniqueCode = L"Z9X87";
    EXPECT_TRUE(ctrl.registerLaboratory(validDto(uniqueCode, L"09876543210", L"z9x87@uklabs.co.uk")).isOK());

    shared_ptr<ClinicalAnalysisLaboratoryService> appService = App::getInstance().getClinicalAnalysisLaboratoryService();
    const optional<shared_ptr<ClinicalAnalysisLaboratory>> found = appService->getByCode(L"z9x87");
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found.value()->getCode(), uniqueCode);

    const list<shared_ptr<ClinicalAnalysisLaboratory>> all = appService->getAll();
    bool listed = false;
    for (const shared_ptr<ClinicalAnalysisLaboratory> &lab : all) {
        if (lab->hasCode(uniqueCode)) {
            listed = true;
            break;
        }
    }
    EXPECT_TRUE(listed);
}
