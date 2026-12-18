#ifndef LETI_ESOFT_26_27_B6_CHEMICALANALYSIS_H
#define LETI_ESOFT_26_27_B6_CHEMICALANALYSIS_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/model/ParameterResult.h"
#include "domain/parameter/Parameter.h"
#include "domain/shared/Result.h"

using namespace std;

class ChemicalAnalysis {
private:
    list<shared_ptr<ParameterResult>> results;

    Result validateNoDuplicates(const list<shared_ptr<ParameterResult>> &paramResults) const;

public:
    ChemicalAnalysis() = default;

    Result addParameterResults(const list<shared_ptr<ParameterResult>> &paramResults);

    void removeParameterResultsByIds(const list<wstring> &parameterIds);

    bool hasResultForParameter(const wstring &parameterId) const;

    optional<shared_ptr<ParameterResult>> getResultForParameter(const wstring &parameterId) const;

    list<shared_ptr<ParameterResult>> getResults() const;

    size_t countResults() const;

    bool isCompleteFor(const list<shared_ptr<Parameter>> &prescribedParameters) const;
};

#endif // LETI_ESOFT_26_27_B6_CHEMICALANALYSIS_H
