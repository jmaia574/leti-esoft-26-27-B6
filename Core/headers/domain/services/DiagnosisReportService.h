#ifndef LETI_ESOFT_26_27_B6_DIAGNOSISREPORTSERVICE_H
#define LETI_ESOFT_26_27_B6_DIAGNOSISREPORTSERVICE_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/dto/ReportDTO.h"
#include "domain/dto/TestForDiagnosisDTO.h"
#include "domain/repositories/RegisteredTestRepository.h"
#include "domain/services/NotificationService.h"
#include "domain/shared/Result.h"

using namespace std;

class DiagnosisReportService {
private:
    shared_ptr<RegisteredTestRepository> testRepo;
    shared_ptr<NotificationService> notificationService;

public:
    DiagnosisReportService(
        shared_ptr<RegisteredTestRepository> testRepo,
        shared_ptr<NotificationService> notificationService
    );

    virtual ~DiagnosisReportService() = default;

    virtual list<TestForDiagnosisDTO> getTestsPendingDiagnosis();

    virtual optional<TestForDiagnosisDTO> getTestForDiagnosis(
        const wstring &testId
    );

    virtual Result createDiagnosisAndReport(const ReportDTO &dto);
};

#endif // LETI_ESOFT_26_27_B6_DIAGNOSISREPORTSERVICE_H