#include <list>
#include <memory>
#include <stdexcept>
#include "gtest/gtest.h"
#include "domain/dto/ClinicalAnalysisLaboratoryDTO.h"
#include "domain/mappers/ClinicalAnalysisLaboratoryMapper.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"

class ClinicalAnalysisLaboratoryFixture : public ::testing::Test {
protected:
    ClinicalAnalysisLaboratory createSampleLab(const wstring &code = L"LAB01") {
        return ClinicalAnalysisLaboratory(
                code,
                L"123 Oxford Street, London",
                L"02079460123",
                L"info@londonlab.co.uk",
                L"08:00",
                L"18:00"
        );
    }
};

TEST_F(ClinicalAnalysisLaboratoryFixture, CreateValidAndTrimsWhitespace) {
    const ClinicalAnalysisLaboratory lab(
            L"  lab01  ",
            L"  123 Oxford Street  ",
            L" 02079460123 ",
            L"  info@londonlab.co.uk  ",
            L" 08:00 ",
            L" 18:00 "
    );

    EXPECT_EQ(lab.getCode(), L"lab01");
    EXPECT_EQ(lab.getAddress(), L"123 Oxford Street");
    EXPECT_EQ(lab.getPhoneNumber(), L"02079460123");
    EXPECT_EQ(lab.getEmail(), L"info@londonlab.co.uk");
    EXPECT_EQ(lab.getOpeningHour(), L"08:00");
    EXPECT_EQ(lab.getClosingHour(), L"18:00");
}

TEST_F(ClinicalAnalysisLaboratoryFixture, EntityIdComparesCaseInsensitivelyWhilePreservingCase) {
    const ClinicalAnalysisLaboratory lowerLab = createSampleLab(L"ab123");
    const ClinicalAnalysisLaboratory upperLab = createSampleLab(L"AB123");
    const ClinicalAnalysisLaboratory otherLab = createSampleLab(L"XY789");

    EXPECT_EQ(lowerLab.getCode(), L"ab123");
    EXPECT_EQ(upperLab.getCode(), L"AB123");
    EXPECT_TRUE(lowerLab == upperLab);
    EXPECT_TRUE(lowerLab.hasId(ClinicalAnalysisLaboratoryId(L"Ab123")));
    EXPECT_FALSE(lowerLab == otherLab);
    EXPECT_TRUE(lowerLab < otherLab);
    EXPECT_FALSE(lowerLab < upperLab);
}

TEST_F(ClinicalAnalysisLaboratoryFixture, TellDontAskPredicatesEnforceCaseAndTrimming) {
    const ClinicalAnalysisLaboratory lab = createSampleLab(L"AbC12");

    EXPECT_TRUE(lab.hasCode(L"abc12"));
    EXPECT_TRUE(lab.hasCode(L" ABC12 "));
    EXPECT_FALSE(lab.hasCode(L"ABC13"));

    EXPECT_TRUE(lab.hasPhoneNumber(L"02079460123"));
    EXPECT_TRUE(lab.hasPhoneNumber(L" 02079460123 "));
    EXPECT_FALSE(lab.hasPhoneNumber(L"02079460999"));

    EXPECT_TRUE(lab.hasEmail(L"INFO@LondonLab.Co.Uk"));
    EXPECT_TRUE(lab.hasEmail(L" info@londonlab.co.uk "));
    EXPECT_FALSE(lab.hasEmail(L"other@londonlab.co.uk"));
}

TEST_F(ClinicalAnalysisLaboratoryFixture, DTOAndMapperRoundTrip) {
    const ClinicalAnalysisLaboratoryDTO dto(
            L"LAB99",
            L"10 Downing Street",
            L"02079250911",
            L"contact@downinglab.gov.uk",
            L"07:30",
            L"19:30"
    );

    const shared_ptr<ClinicalAnalysisLaboratory> lab = ClinicalAnalysisLaboratoryMapper::toModel(dto);
    ASSERT_NE(lab, nullptr);
    EXPECT_EQ(lab->getCode(), L"LAB99");
    EXPECT_EQ(lab->getAddress(), L"10 Downing Street");
    EXPECT_EQ(lab->getPhoneNumber(), L"02079250911");
    EXPECT_EQ(lab->getEmail(), L"contact@downinglab.gov.uk");
    EXPECT_EQ(lab->getOpeningHour(), L"07:30");
    EXPECT_EQ(lab->getClosingHour(), L"19:30");

    const ClinicalAnalysisLaboratoryDTO back = ClinicalAnalysisLaboratoryMapper::toDTO(*lab);
    EXPECT_EQ(back.code, L"LAB99");
    EXPECT_EQ(back.address, L"10 Downing Street");
    EXPECT_EQ(back.phoneNumber, L"02079250911");
    EXPECT_EQ(back.email, L"contact@downinglab.gov.uk");
    EXPECT_EQ(back.openingHour, L"07:30");
    EXPECT_EQ(back.closingHour, L"19:30");

    const ClinicalAnalysisLaboratoryDTO backFromPtr = ClinicalAnalysisLaboratoryMapper::toDTO(lab);
    EXPECT_EQ(backFromPtr.code, L"LAB99");
    EXPECT_THROW(ClinicalAnalysisLaboratoryMapper::toDTO(shared_ptr<ClinicalAnalysisLaboratory>(nullptr)),
                 invalid_argument);

    const list<ClinicalAnalysisLaboratoryDTO> listDtos =
            ClinicalAnalysisLaboratoryMapper::toDTO(list<shared_ptr<ClinicalAnalysisLaboratory>>{lab});
    ASSERT_EQ(listDtos.size(), 1u);
    EXPECT_EQ(listDtos.front().code, L"LAB99");
}

TEST_F(ClinicalAnalysisLaboratoryFixture, RejectsInvalidCode) {
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidCode(L""));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidCode(L"LAB1"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidCode(L"LAB001"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidCode(L"LA 01"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidCode(L"LA-01"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidCode(L"LA@01"));

    EXPECT_THROW(ClinicalAnalysisLaboratory(L"LAB1", L"Addr", L"123", L"a@b.com", L"08:00", L"18:00"), invalid_argument);
}

TEST_F(ClinicalAnalysisLaboratoryFixture, RejectsEmptyOrWhitespaceAddress) {
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidAddress(L""));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidAddress(L"   \t\n"));
    EXPECT_THROW(ClinicalAnalysisLaboratory(L"LAB01", L"   ", L"123", L"a@b.com", L"08:00", L"18:00"), invalid_argument);
}

TEST_F(ClinicalAnalysisLaboratoryFixture, ValidatesPhoneNumber) {
    EXPECT_TRUE(ClinicalAnalysisLaboratory::isValidPhoneNumber(L"1"));
    EXPECT_TRUE(ClinicalAnalysisLaboratory::isValidPhoneNumber(L"02079460123"));
    EXPECT_TRUE(ClinicalAnalysisLaboratory::isValidPhoneNumber(L"123456789012345"));

    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidPhoneNumber(L""));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidPhoneNumber(L"1234567890123456")); // 16 digits
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidPhoneNumber(L"+442079460123"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidPhoneNumber(L"020-7946-0123"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidPhoneNumber(L"020 7946 0123"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidPhoneNumber(L"020abc123"));

    EXPECT_THROW(ClinicalAnalysisLaboratory(L"LAB01", L"Addr", L"1234567890123456", L"a@b.com", L"08:00", L"18:00"),
                 invalid_argument);
}

TEST_F(ClinicalAnalysisLaboratoryFixture, ValidatesEmailFormat) {
    EXPECT_TRUE(ClinicalAnalysisLaboratory::isValidEmail(L"lab@uklabs.co.uk"));
    EXPECT_TRUE(ClinicalAnalysisLaboratory::isValidEmail(L"user.name@example.org"));

    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L""));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"notanemail"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"@domain.com"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user@"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user@domain"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user@domain."));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user@domain.com."));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user@domain..com"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L".user@domain.com"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user.@domain.com"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user..name@domain.com"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user@domain.1"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user@@domain.com"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidEmail(L"user @domain.com"));

    EXPECT_THROW(ClinicalAnalysisLaboratory(L"LAB01", L"Addr", L"123", L"invalid", L"08:00", L"18:00"), invalid_argument);
}

TEST_F(ClinicalAnalysisLaboratoryFixture, ValidatesTimeFormatAndOperatingHours) {
    EXPECT_TRUE(ClinicalAnalysisLaboratory::isValidTimeFormat(L"00:00"));
    EXPECT_TRUE(ClinicalAnalysisLaboratory::isValidTimeFormat(L"23:59"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidTimeFormat(L"8:00"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidTimeFormat(L"24:00"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::isValidTimeFormat(L"12:60"));

    EXPECT_TRUE(ClinicalAnalysisLaboratory::areValidOperatingHours(L"08:00", L"18:00"));
    EXPECT_TRUE(ClinicalAnalysisLaboratory::areValidOperatingHours(L"09:00", L"09:01"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::areValidOperatingHours(L"08:00", L"08:00"));
    EXPECT_FALSE(ClinicalAnalysisLaboratory::areValidOperatingHours(L"18:00", L"08:00"));

    EXPECT_THROW(ClinicalAnalysisLaboratory(L"LAB01", L"Addr", L"123", L"a@b.com", L"25:00", L"26:00"), invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory(L"LAB01", L"Addr", L"123", L"a@b.com", L"08:00", L"24:00"), invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory(L"LAB01", L"Addr", L"123", L"a@b.com", L"08:00", L"08:00"), invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory(L"LAB01", L"Addr", L"123", L"a@b.com", L"18:00", L"08:00"), invalid_argument);
}
