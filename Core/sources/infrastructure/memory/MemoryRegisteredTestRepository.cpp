#include "infrastructure/memory/MemoryRegisteredTestRepository.h"

#include "domain/shared/StringUtils.h"

Result MemoryRegisteredTestRepository::save(shared_ptr<RegisteredTest> obj) {
    if (!obj) {
        return Result::NOK(L"RegisteredTest object not provided!");
    }

    // Ensure sample barcodes are unique across distinct tests.
    for (const shared_ptr<Sample> &sample : obj->getSamples()) {
        if (!sample) {
            continue;
        }
        const optional<shared_ptr<RegisteredTest>> existing =
                getBySampleBarcode(sample->getBarcode());
        if (existing.has_value() && existing.value() != obj) {
            return Result::NOK(
                L"Sample barcode is already associated with another registered test: "
                + sample->getBarcode()
            );
        }
    }

    return MemoryRepository<RegisteredTest, RegisteredTestId>::save(obj);
}

optional<shared_ptr<RegisteredTest>> MemoryRegisteredTestRepository::getById(const wstring &testId) {
    const wstring trimmed = StringUtils::trim(testId);
    if (!RegisteredTestId::isValidTestId(trimmed)) {
        return nullopt;
    }
    return MemoryRepository<RegisteredTest, RegisteredTestId>::getById(
            make_shared<RegisteredTestId>(trimmed)
    );
}

optional<shared_ptr<RegisteredTest>>
MemoryRegisteredTestRepository::getBySampleBarcode(const wstring &sampleBarcode) {
    const wstring trimmed = StringUtils::trim(sampleBarcode);
    if (trimmed.empty()) {
        return nullopt;
    }
    for (const shared_ptr<RegisteredTest> &test : this->container) {
        if (test && test->hasSampleBarcode(trimmed)) {
            return make_optional<shared_ptr<RegisteredTest>>(test);
        }
    }
    return nullopt;
}
