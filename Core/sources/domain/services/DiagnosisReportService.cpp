#include "domain/services/DiagnosisReportService.h"

#include <stdexcept>
#include <utility>
#include "domain/mappers/DiagnosisReportMapper.h"
#include "domain/shared/StringUtils.h"

namespace {

wstring widenAsciiMessage(const char *message) {
    if (message == nullptr) {
        return L"Validation failed.";
    }
    const string text(message);
    return wstring(text.begin(), text.end());
}

} // namespace

DiagnosisReportService::DiagnosisReportService(
    shared_ptr<RegisteredTestRepository> testRepo,
    shared_ptr<NotificationService> notificationService
) : testRepo(std::move(testRepo)),
    notificationService(std::move(notificationService)) {
    if (!this->testRepo) {
        throw invalid_argument(
            "DiagnosisReportService requires a valid RegisteredTestRepository."
        );
    }
    if (!this->notificationService) {
        throw invalid_argument(
            "DiagnosisReportService requires a valid NotificationService."
        );
    }
}

list<TestForDiagnosisDTO> DiagnosisReportService::getTestsPendingDiagnosis() {
    list<TestForDiagnosisDTO> result;
    const list<shared_ptr<RegisteredTest>> pendingTests =
        this->testRepo->getPendingDiagnosis();

    for (const shared_ptr<RegisteredTest> &test : pendingTests) {
        if (test) {
            result.push_back(DiagnosisReportMapper::toTestForDiagnosisDTO(test));
        }
    }

    return result;
}

optional<TestForDiagnosisDTO> DiagnosisReportService::getTestForDiagnosis(
    const wstring &testId
) {
    const wstring trimmedId = StringUtils::trim(testId);
    if (trimmedId.empty()) {
        return nullopt;
    }

    const optional<shared_ptr<RegisteredTest>> testOpt =
        this->testRepo->getById(trimmedId);
    if (!testOpt.has_value() || !testOpt.value()) {
        return nullopt;
    }

    const shared_ptr<RegisteredTest> test = testOpt.value();
    if (!test->isPendingDiagnosis()) {
        return nullopt;
    }

    return make_optional<TestForDiagnosisDTO>(
        DiagnosisReportMapper::toTestForDiagnosisDTO(test)
    );
}

Result DiagnosisReportService::createDiagnosisAndReport(const ReportDTO &dto) {
    const wstring trimmedTestId = StringUtils::trim(dto.testId);
    if (trimmedTestId.empty()) {
        return Result::NOK(L"Test identifier must be provided.");
    }

    const optional<shared_ptr<RegisteredTest>> testOpt =
        this->testRepo->getById(trimmedTestId);
    if (!testOpt.has_value() || !testOpt.value()) {
        return Result::NOK(L"Registered test not found.");
    }

    const shared_ptr<RegisteredTest> test = testOpt.value();

    shared_ptr<Report> report;
    try {
        report = DiagnosisReportMapper::toReportModel(dto);
    } catch (const invalid_argument &ex) {
        return Result::NOK(widenAsciiMessage(ex.what()));
    }

    const Result assignResult = test->assignReport(report);
    if (assignResult.isNOK()) {
        return assignResult;
    }

    try {
        const Result saveResult = this->testRepo->save(test);
        if (saveResult.isNOK()) {
            test->clearReport();
            return saveResult;
        }
    } catch (...) {
        test->clearReport();
        throw;
    }

    const shared_ptr<Client> client = test->getClient();
    const Result notifyResult = this->notificationService->notifyClientResultsAvailable(
        client->getName(),
        client->getPhoneNumber(),
        client->getEmail(),
        test->getTestId()
    );

    if (notifyResult.isNOK()) {
        return Result::NOK(
            L"Report saved, but client notification failed: " +
            notifyResult.getMessage()
        );
    }

    return Result::OK();
}