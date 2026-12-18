#include "domain/mappers/DiagnosisReportMapper.h"

#include <stdexcept>
#include <vector>

TestForDiagnosisDTO DiagnosisReportMapper::toTestForDiagnosisDTO(
    const shared_ptr<RegisteredTest> &test
) {
    if (!test) {
        throw invalid_argument("RegisteredTest cannot be null.");
    }

    const shared_ptr<Client> client = test->getClient();
    const wstring clientName = client ? client->getName() : L"";
    const wstring citizenCard = client ? client->getCitizenCardNumber() : L"";
    const wstring clientTif = client ? client->getTaxIdentificationNumber() : L"";

    vector<wstring> formattedResults;
    for (const ParameterResult &paramResult : test->getParameterResults()) {
        formattedResults.push_back(paramResult.toFormattedString());
    }

    return TestForDiagnosisDTO(
        test->getTestId(),
        clientName,
        citizenCard,
        clientTif,
        test->getLaboratoryCode(),
        test->getTestTypeCode(),
        test->getDateOfPrescription(),
        test->getSampleCollectionDate(),
        formattedResults
    );
}

shared_ptr<Report> DiagnosisReportMapper::toReportModel(const ReportDTO &dto) {
    return make_shared<Report>(dto.diagnosis, dto.reportText, dto.createdAt);
}

ReportDTO DiagnosisReportMapper::toReportDTO(const wstring &testId,
                                             const shared_ptr<Report> &report) {
    if (!report) {
        throw invalid_argument("Report cannot be null.");
    }

    return ReportDTO(
        testId,
        report->getDiagnosisDescription(),
        report->getText(),
        report->getCreatedAt()
    );
}