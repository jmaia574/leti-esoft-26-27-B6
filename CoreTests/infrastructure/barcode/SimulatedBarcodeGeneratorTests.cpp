#include <set>
#include <algorithm>
#include "gtest/gtest.h"
#include "infrastructure/barcode/SimulatedBarcodeGenerator.h"

// AC40-1, AC40-9, AC40-10: simulated strings, not rendered barcode symbols.
TEST(SimulatedBarcodeGeneratorTests, GeneratesDistinctCode128RepresentableStrings) {
    SimulatedBarcodeGenerator generator;
    BarcodeGenerator &api = generator;
    std::set<std::wstring> codes;
    for (int i = 0; i < 100; ++i) {
        const auto code = api.generateBarcode();
        EXPECT_FALSE(code.empty());
        EXPECT_TRUE(std::all_of(code.begin(), code.end(), [](wchar_t c) {
            return c >= L' ' && c <= L'~';
        }));
        EXPECT_TRUE(codes.insert(code).second);
    }
    EXPECT_EQ(codes.size(), 100u);
}
