#include "domain/model/ChemicalAnalysis.h"

#include <set>
#include "domain/shared/StringUtils.h"

Result ChemicalAnalysis::validateNoDuplicates(const list<shared_ptr<ParameterResult>> &paramResults) const {
    if (paramResults.empty()) {
        return Result::NOK(L"At least one parameter result must be provided.");
    }

    set<wstring> seenInBatch;
    for (const shared_ptr<ParameterResult> &paramResult : paramResults) {
        if (!paramResult) {
            return Result::NOK(L"Parameter result cannot be null.");
        }
        const wstring &paramId = paramResult->getParameterId();
        if (seenInBatch.find(paramId) != seenInBatch.end()) {
            return Result::NOK(L"Duplicate parameter result in submission for parameter: " + paramId);
        }
        if (hasResultForParameter(paramId)) {
            return Result::NOK(L"A result has already been recorded for parameter: " + paramId);
        }
        seenInBatch.insert(paramId);
    }

    return Result::OK();
}

Result ChemicalAnalysis::addParameterResults(const list<shared_ptr<ParameterResult>> &paramResults) {
    Result validation = validateNoDuplicates(paramResults);
    if (validation.isNOK()) {
        return validation;
    }

    for (const shared_ptr<ParameterResult> &paramResult : paramResults) {
        this->results.push_back(paramResult);
    }

    return Result::OK();
}

void ChemicalAnalysis::removeParameterResultsByIds(const list<wstring> &parameterIds) {
    set<wstring> toRemove;
    for (const wstring &id : parameterIds) {
        toRemove.insert(StringUtils::trim(id));
    }

    this->results.remove_if([&toRemove](const shared_ptr<ParameterResult> &entry) {
        return entry && toRemove.find(entry->getParameterId()) != toRemove.end();
    });
}

bool ChemicalAnalysis::hasResultForParameter(const wstring &parameterId) const {
    const wstring trimmed = StringUtils::trim(parameterId);
    for (const shared_ptr<ParameterResult> &entry : this->results) {
        if (entry && entry->hasParameterId(trimmed)) {
            return true;
        }
    }
    return false;
}

optional<shared_ptr<ParameterResult>>
ChemicalAnalysis::getResultForParameter(const wstring &parameterId) const {
    const wstring trimmed = StringUtils::trim(parameterId);
    for (const shared_ptr<ParameterResult> &entry : this->results) {
        if (entry && entry->hasParameterId(trimmed)) {
            return make_optional<shared_ptr<ParameterResult>>(entry);
        }
    }
    return nullopt;
}

list<shared_ptr<ParameterResult>> ChemicalAnalysis::getResults() const {
    return this->results;
}

size_t ChemicalAnalysis::countResults() const {
    return this->results.size();
}

bool ChemicalAnalysis::isCompleteFor(const list<shared_ptr<Parameter>> &prescribedParameters) const {
    if (prescribedParameters.empty()) {
        return false;
    }
    for (const shared_ptr<Parameter> &param : prescribedParameters) {
        if (!param || !hasResultForParameter(param->getID())) {
            return false;
        }
    }
    return true;
}
