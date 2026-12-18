#include <gtest/gtest.h>

#include "domain/testType/TestType.h"
#include "infrastructure/memory/MemoryTestTypeRepository.h"
#include <algorithm>
#include "application/App.h"
#include "application/testType/RegisterTestTypeController.h"
#include "presentation/RegisterTestTypeView.h"

#include <sstream>
#include <stdexcept>

TEST(TestTypeTests, StoresAllAssignmentDefinedAttributes) {
    const TestType testType(L"0123", L"A1b2C", L"Blood sample collection");

    EXPECT_EQ(testType.getInternalCode(), L"0123");
    EXPECT_EQ(testType.getNhsCode(), L"A1b2C");
    EXPECT_EQ(
        testType.getCollectionMethodDescription(),
        L"Blood sample collection"
    );
}

TEST(TestTypeTests, AcceptsInternalCodeWithExactlyFourDigits) {
    EXPECT_TRUE(TestType::isValidInternalCode(L"0123"));
}

TEST(TestTypeTests, RejectsInvalidInternalCodeValues) {
    EXPECT_FALSE(TestType::isValidInternalCode(L""));
    EXPECT_FALSE(TestType::isValidInternalCode(L"123"));
    EXPECT_FALSE(TestType::isValidInternalCode(L"12345"));
    EXPECT_FALSE(TestType::isValidInternalCode(L"12A3"));
    EXPECT_FALSE(TestType::isValidInternalCode(L"12 3"));
}

TEST(TestTypeTests, AcceptsNhsCodeWithFiveAlphanumericCharacters) {
    EXPECT_TRUE(TestType::isValidNhsCode(L"A1b2C"));
    EXPECT_TRUE(TestType::isValidNhsCode(L"12345"));
}

TEST(TestTypeTests, RejectsInvalidNhsCodeValues) {
    EXPECT_FALSE(TestType::isValidNhsCode(L""));
    EXPECT_FALSE(TestType::isValidNhsCode(L"AB12"));
    EXPECT_FALSE(TestType::isValidNhsCode(L"ABC123"));
    EXPECT_FALSE(TestType::isValidNhsCode(L"AB@12"));
    EXPECT_FALSE(TestType::isValidNhsCode(L"AB 12"));
}

TEST(TestTypeTests, ConstructorRejectsInvalidInternalCode) {
    EXPECT_THROW(
        TestType(L"12A3", L"A1b2C", L"Sample collection"),
        std::invalid_argument
    );
}

TEST(TestTypeTests, ConstructorRejectsInvalidNhsCode) {
    EXPECT_THROW(
        TestType(L"0123", L"AB@12", L"Sample collection"),
        std::invalid_argument
    );
}

TEST(MemoryTestTypeRepositoryTests, CreatesAndSavesTestType) {
    MemoryTestTypeRepository repo;
    const auto testType = std::make_shared<TestType>(L"0123", L"A1b2C", L"Sample collection");

    EXPECT_TRUE(repo.save(testType).isOK());
    ASSERT_EQ(repo.getById(L"0123").value(), testType);
    EXPECT_EQ(repo.count(), 1);
}

TEST(MemoryTestTypeRepositoryTests, RejectsDuplicateInternalCode) {
    MemoryTestTypeRepository repo;
    const auto first = std::make_shared<TestType>(L"0123", L"A1b2C", L"First collection method");
    const auto duplicate = std::make_shared<TestType>(L"0123", L"Z9y8X", L"Second collection method");

    EXPECT_TRUE(repo.save(first).isOK());
    EXPECT_FALSE(repo.save(duplicate).isOK());
    EXPECT_EQ(repo.count(), 1);
}

TEST(MemoryTestTypeRepositoryTests, RejectsDuplicateNhsCode) {
    MemoryTestTypeRepository repo;
    const auto first = std::make_shared<TestType>(L"0123", L"A1b2C", L"First collection method");
    const auto duplicate = std::make_shared<TestType>(L"4567", L"A1b2C", L"Second collection method");

    EXPECT_TRUE(repo.save(first).isOK());
    EXPECT_FALSE(repo.save(duplicate).isOK());
    EXPECT_EQ(repo.count(), 1);
}

TEST(MemoryTestTypeRepositoryTests, RejectsDuplicateNhsCodeIgnoringCase) {
    MemoryTestTypeRepository repo;
    const auto first = std::make_shared<TestType>(L"0123", L"AB123", L"First collection method");
    const auto duplicate = std::make_shared<TestType>(L"4567", L"ab123", L"Second collection method");

    ASSERT_TRUE(repo.save(first).isOK());
    EXPECT_FALSE(repo.save(duplicate).isOK());
    EXPECT_EQ(repo.count(), 1);
}

TEST(MemoryTestTypeRepositoryTests, SavesTestTypeWithValidatedAttributes) {
    MemoryTestTypeRepository repo;

    const auto testType = std::make_shared<TestType>(
        L"0123",
        L"A1b2C",
        L"Sample collection"
    );

    ASSERT_TRUE(repo.save(testType).isOK());
    const auto stored = repo.getById(L"0123");
    ASSERT_TRUE(stored.has_value());
    EXPECT_EQ((*stored)->getInternalCode(), L"0123");
}

TEST(AppTests, ReturnsTheSameApplicationInstance) {
    EXPECT_EQ(&App::getInstance(), &App::getInstance());
}

TEST(RegisterTestTypeControllerTests, UsesApplicationRepositoryByDefault) {
    RegisterTestTypeController controller;

    ASSERT_TRUE(controller.registerTestType(
        L"9876",
        L"Z9Y8X",
        L"Application repository test"
    ));

    const auto testTypes = App::getInstance().getTestTypeService()->getAll();
    const auto found = std::find_if(testTypes.begin(), testTypes.end(),
        [](const auto &testType) { return testType->getInternalCode() == L"9876"; });
    ASSERT_NE(found, testTypes.end());
    EXPECT_EQ((*found)->getNhsCode(), L"Z9Y8X");
}

TEST(RegisterTestTypeControllerTests, RegistersValidTestType) {
    auto repo = std::make_shared<MemoryTestTypeRepository>();
    RegisterTestTypeController controller(std::make_shared<TestTypeService>(repo));

    EXPECT_TRUE(controller.registerTestType(
        L"0123",
        L"A1b2C",
        L"Sample collection"
    ));
    EXPECT_EQ(repo->count(), 1);
}

TEST(RegisterTestTypeControllerTests, RetainsSubmittedAttributes) {
    auto repo = std::make_shared<MemoryTestTypeRepository>();
    RegisterTestTypeController controller(std::make_shared<TestTypeService>(repo));

    ASSERT_TRUE(controller.registerTestType(
        L"0123",
        L"A1b2C",
        L"Sample collection"
    ));

    const auto found = repo->getById(L"0123");
    ASSERT_TRUE(found.has_value());
    const auto registered = *found;
    EXPECT_EQ(registered->getNhsCode(), L"A1b2C");
    EXPECT_EQ(
        registered->getCollectionMethodDescription(),
        L"Sample collection"
    );
}

TEST(RegisterTestTypeControllerTests, RejectsDuplicateNhsCodeIgnoringCase) {
    auto repo = std::make_shared<MemoryTestTypeRepository>();
    RegisterTestTypeController controller(std::make_shared<TestTypeService>(repo));

    EXPECT_TRUE(controller.registerTestType(
        L"0123",
        L"A1b2C",
        L"First method"
    ));
    EXPECT_FALSE(controller.registerTestType(
        L"4567",
        L"a1B2c",
        L"Second method"
    ));
    EXPECT_EQ(repo->count(), 1);
}

TEST(RegisterTestTypeControllerTests, RejectsDuplicateInternalCode) {
    auto repo = std::make_shared<MemoryTestTypeRepository>();
    RegisterTestTypeController controller(std::make_shared<TestTypeService>(repo));

    ASSERT_TRUE(controller.registerTestType(
        L"0123",
        L"A1b2C",
        L"First method"
    ));
    EXPECT_FALSE(controller.registerTestType(
        L"0123",
        L"Z9y8X",
        L"Second method"
    ));
    EXPECT_EQ(repo->count(), 1);
}

TEST(RegisterTestTypeControllerTests, DoesNotStoreInvalidTestType) {
    auto repo = std::make_shared<MemoryTestTypeRepository>();
    RegisterTestTypeController controller(std::make_shared<TestTypeService>(repo));

    EXPECT_THROW(
        controller.registerTestType(L"123", L"A1b2C", L"Sample collection"),
        std::invalid_argument
    );
    EXPECT_EQ(repo->count(), 0);
}

TEST(RegisterTestTypeControllerTests, DoesNotStoreTestTypeWithInvalidNhsCode) {
    auto repo = std::make_shared<MemoryTestTypeRepository>();
    RegisterTestTypeController controller(std::make_shared<TestTypeService>(repo));

    EXPECT_THROW(
        controller.registerTestType(
            L"0123",
            L"AB@12",
            L"Sample collection"
        ),
        std::invalid_argument
    );
    EXPECT_EQ(repo->count(), 0);
}

TEST(RegisterTestTypeViewTests, CollectsInputAndDisplaysSuccess) {
    auto repo = std::make_shared<MemoryTestTypeRepository>();
    RegisterTestTypeController controller(std::make_shared<TestTypeService>(repo));
    RegisterTestTypeView view(controller);
    std::wistringstream input(
        L"0123\nA1b2C\nSample collection\n"
    );
    std::wostringstream output;

    view.show(input, output);

    EXPECT_NE(
        output.str().find(L"Test type registered successfully"),
        std::wstring::npos
    );
    EXPECT_EQ(repo->count(), 1);
}

TEST(RegisterTestTypeViewTests, DisplaysRejectionForDuplicateCode) {
    auto repo = std::make_shared<MemoryTestTypeRepository>();
    RegisterTestTypeController controller(std::make_shared<TestTypeService>(repo));
    RegisterTestTypeView view(controller);
    std::wistringstream firstInput(
        L"0123\nA1b2C\nFirst method\n"
    );
    std::wostringstream firstOutput;
    view.show(firstInput, firstOutput);

    std::wistringstream duplicateInput(
        L"4567\na1B2c\nSecond method\n"
    );
    std::wostringstream duplicateOutput;
    view.show(duplicateInput, duplicateOutput);

    EXPECT_NE(
        duplicateOutput.str().find(L"already exists"),
        std::wstring::npos
    );
    EXPECT_EQ(repo->count(), 1);
}

TEST(RegisterTestTypeViewTests, DisplaysValidationFailure) {
    auto repo = std::make_shared<MemoryTestTypeRepository>();
    RegisterTestTypeController controller(std::make_shared<TestTypeService>(repo));
    RegisterTestTypeView view(controller);
    std::wistringstream input(
        L"12x3\nA1b2C\nSample collection\n"
    );
    std::wostringstream output;

    view.show(input, output);

    EXPECT_NE(
        output.str().find(L"Internal Code must contain exactly four digits"),
        std::wstring::npos
    );
    EXPECT_EQ(repo->count(), 0);
}
