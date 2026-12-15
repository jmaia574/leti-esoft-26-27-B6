#include <memory>
#include <optional>
#include <stdexcept>
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/services/ClinicalAnalysisLaboratoryService.h"
#include "../repositories/ClinicalAnalysisLaboratoryRepositoryMock.h"

using ::testing::_;
using ::testing::Return;

class ClinicalAnalysisLaboratoryServiceFixture : public ::testing::Test {
protected:
    ClinicalAnalysisLaboratoryDTO createValidDto(const wstring &code = L"LAB01",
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

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, RejectsNullRepository) {
    EXPECT_THROW(ClinicalAnalysisLaboratoryService(nullptr), invalid_argument);
}

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, CreateWithValidDTO) {
    shared_ptr<ClinicalAnalysisLaboratoryRepositoryMock> repo =
            make_shared<ClinicalAnalysisLaboratoryRepositoryMock>();
    ClinicalAnalysisLaboratoryService service(repo);

    shared_ptr<ClinicalAnalysisLaboratory> lab = service.create(createValidDto());
    ASSERT_NE(lab, nullptr);
    EXPECT_EQ(lab->getCode(), L"LAB01");
}

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, CreateWithInvalidDTOThrows) {
    shared_ptr<ClinicalAnalysisLaboratoryRepositoryMock> repo =
            make_shared<ClinicalAnalysisLaboratoryRepositoryMock>();
    ClinicalAnalysisLaboratoryService service(repo);

    ClinicalAnalysisLaboratoryDTO invalidDto = createValidDto();
    invalidDto.code = L"L1";
    EXPECT_THROW(service.create(invalidDto), invalid_argument);
}

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, AddOrUpdateWithUniqueLaboratorySucceeds) {
    shared_ptr<ClinicalAnalysisLaboratoryRepositoryMock> repo =
            make_shared<ClinicalAnalysisLaboratoryRepositoryMock>();
    ClinicalAnalysisLaboratoryService service(repo);

    shared_ptr<ClinicalAnalysisLaboratory> lab = service.create(createValidDto());

    EXPECT_CALL(*repo, getById(wstring(L"LAB01"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByPhoneNumber(wstring(L"02079460123"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByEmail(wstring(L"info@londonlab.co.uk"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, save(lab)).Times(1).WillOnce(Return(Result::OK()));

    EXPECT_TRUE(service.addOrUpdate(lab).isOK());
}

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, AddOrUpdateRejectsDuplicateCode) {
    shared_ptr<ClinicalAnalysisLaboratoryRepositoryMock> repo =
            make_shared<ClinicalAnalysisLaboratoryRepositoryMock>();
    ClinicalAnalysisLaboratoryService service(repo);

    shared_ptr<ClinicalAnalysisLaboratory> existing = service.create(createValidDto(L"LAB01"));
    shared_ptr<ClinicalAnalysisLaboratory> candidate = service.create(createValidDto(L"lab01", L"111", L"a@b.com"));

    EXPECT_CALL(*repo, getById(wstring(L"lab01"))).Times(1).WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(_)).Times(0);

    EXPECT_TRUE(service.addOrUpdate(candidate).isNOK());
}

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, AddOrUpdateRejectsDuplicatePhoneNumber) {
    shared_ptr<ClinicalAnalysisLaboratoryRepositoryMock> repo =
            make_shared<ClinicalAnalysisLaboratoryRepositoryMock>();
    ClinicalAnalysisLaboratoryService service(repo);

    shared_ptr<ClinicalAnalysisLaboratory> existing = service.create(createValidDto(L"LAB01", L"02079460123"));
    shared_ptr<ClinicalAnalysisLaboratory> candidate = service.create(createValidDto(L"LAB02", L"02079460123", L"b@b.com"));

    EXPECT_CALL(*repo, getById(wstring(L"LAB02"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByPhoneNumber(wstring(L"02079460123"))).Times(1).WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(_)).Times(0);

    EXPECT_TRUE(service.addOrUpdate(candidate).isNOK());
}

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, AddOrUpdateRejectsDuplicateEmail) {
    shared_ptr<ClinicalAnalysisLaboratoryRepositoryMock> repo =
            make_shared<ClinicalAnalysisLaboratoryRepositoryMock>();
    ClinicalAnalysisLaboratoryService service(repo);

    shared_ptr<ClinicalAnalysisLaboratory> existing = service.create(createValidDto(L"LAB01", L"111", L"info@lab.co.uk"));
    shared_ptr<ClinicalAnalysisLaboratory> candidate = service.create(createValidDto(L"LAB02", L"222", L"INFO@LAB.CO.UK"));

    EXPECT_CALL(*repo, getById(wstring(L"LAB02"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByPhoneNumber(wstring(L"222"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByEmail(wstring(L"INFO@LAB.CO.UK"))).Times(1).WillOnce(Return(make_optional(existing)));
    EXPECT_CALL(*repo, save(_)).Times(0);

    EXPECT_TRUE(service.addOrUpdate(candidate).isNOK());
}

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, AddOrUpdateRejectsNullAndPropagatesRepositoryError) {
    shared_ptr<ClinicalAnalysisLaboratoryRepositoryMock> repo =
            make_shared<ClinicalAnalysisLaboratoryRepositoryMock>();
    ClinicalAnalysisLaboratoryService service(repo);

    EXPECT_TRUE(service.addOrUpdate(nullptr).isNOK());

    shared_ptr<ClinicalAnalysisLaboratory> lab = service.create(createValidDto());
    EXPECT_CALL(*repo, getById(wstring(L"LAB01"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByPhoneNumber(wstring(L"02079460123"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, getByEmail(wstring(L"info@londonlab.co.uk"))).Times(1).WillOnce(Return(nullopt));
    EXPECT_CALL(*repo, save(lab)).Times(1).WillOnce(Return(Result::NOK(L"Database write failure")));

    const Result res = service.addOrUpdate(lab);
    EXPECT_TRUE(res.isNOK());
    EXPECT_EQ(res.getMessage(), L"Database write failure");
}

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, AddOrUpdateAllowsUpdatingSameStoredInstance) {
    shared_ptr<ClinicalAnalysisLaboratoryRepositoryMock> repo =
            make_shared<ClinicalAnalysisLaboratoryRepositoryMock>();
    ClinicalAnalysisLaboratoryService service(repo);

    shared_ptr<ClinicalAnalysisLaboratory> lab = service.create(createValidDto());

    EXPECT_CALL(*repo, getById(wstring(L"LAB01"))).Times(1).WillOnce(Return(make_optional(lab)));
    EXPECT_CALL(*repo, getByPhoneNumber(wstring(L"02079460123"))).Times(1).WillOnce(Return(make_optional(lab)));
    EXPECT_CALL(*repo, getByEmail(wstring(L"info@londonlab.co.uk"))).Times(1).WillOnce(Return(make_optional(lab)));
    EXPECT_CALL(*repo, save(lab)).Times(1).WillOnce(Return(Result::OK()));

    EXPECT_TRUE(service.addOrUpdate(lab).isOK());
}

TEST_F(ClinicalAnalysisLaboratoryServiceFixture, DelegatesGetByCodeAndGetAllToRepository) {
    shared_ptr<ClinicalAnalysisLaboratoryRepositoryMock> repo =
            make_shared<ClinicalAnalysisLaboratoryRepositoryMock>();
    ClinicalAnalysisLaboratoryService service(repo);

    shared_ptr<ClinicalAnalysisLaboratory> lab = service.create(createValidDto());

    EXPECT_CALL(*repo, getById(wstring(L"LAB01"))).Times(1).WillOnce(Return(make_optional(lab)));
    EXPECT_CALL(*repo, getAll()).Times(1).WillOnce(Return(list<shared_ptr<ClinicalAnalysisLaboratory>>{lab}));

    const optional<shared_ptr<ClinicalAnalysisLaboratory>> fetched = service.getByCode(L"LAB01");
    ASSERT_TRUE(fetched.has_value());
    EXPECT_EQ(fetched.value(), lab);

    const list<shared_ptr<ClinicalAnalysisLaboratory>> all = service.getAll();
    ASSERT_EQ(all.size(), 1u);
    EXPECT_EQ(all.front(), lab);
}
