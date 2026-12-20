#ifndef LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORYMOCK_H
#define LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORYMOCK_H

#include "gmock/gmock.h"
#include "domain/repositories/RegisteredTestRepository.h"

class RegisteredTestRepositoryMock : public RegisteredTestRepository {
public:
    MOCK_METHOD(Result, save, (shared_ptr<RegisteredTest> obj), (override));
    MOCK_METHOD(Result, remove, (shared_ptr<RegisteredTest> obj), (override));
    MOCK_METHOD(list<shared_ptr<RegisteredTest>>, getAll, (), (override));
    MOCK_METHOD(optional<shared_ptr<RegisteredTest>>, getById, (shared_ptr<RegisteredTestId> id), (override));
    MOCK_METHOD(optional<shared_ptr<RegisteredTest>>, getById, (const wstring &testId), (override));
    MOCK_METHOD(list<shared_ptr<RegisteredTest>>, getPendingDiagnosis, (), (override));
    MOCK_METHOD(list<shared_ptr<RegisteredTest>>, getByClientCitizenCardNumber, (const wstring &citizenCardNumber), (override));
    MOCK_METHOD(optional<shared_ptr<RegisteredTest>>, getBySampleBarcode, (const wstring &sampleBarcode), (override));
    MOCK_METHOD(bool, isEmpty, (), (override));
    MOCK_METHOD(long, count, (), (override));
};

#endif // LETI_ESOFT_26_27_B6_REGISTEREDTESTREPOSITORYMOCK_H