#ifndef LETI_ESOFT_26_27_B6_SIMULATEDBARCODEGENERATOR_H
#define LETI_ESOFT_26_27_B6_SIMULATEDBARCODEGENERATOR_H

#include <cstdint>
#include "domain/services/BarcodeGenerator.h"

class SimulatedBarcodeGenerator : public BarcodeGenerator {
private:
    std::uint64_t lastNumber = 0;

public:
    SimulatedBarcodeGenerator() = default;
    SimulatedBarcodeGenerator(const SimulatedBarcodeGenerator &) = delete;
    SimulatedBarcodeGenerator &operator=(const SimulatedBarcodeGenerator &) = delete;

    std::wstring generateBarcode() override;
};

#endif // LETI_ESOFT_26_27_B6_SIMULATEDBARCODEGENERATOR_H
