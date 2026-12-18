#include "infrastructure/barcode/SimulatedBarcodeGenerator.h"

#include <limits>
#include <stdexcept>

std::wstring SimulatedBarcodeGenerator::generateBarcode() {
    if (lastNumber == std::numeric_limits<std::uint64_t>::max()) {
        throw std::overflow_error("Barcode sequence exhausted.");
    }

    ++lastNumber;
    return L"UKL-" + std::to_wstring(lastNumber);
}
