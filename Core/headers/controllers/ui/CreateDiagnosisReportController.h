#ifndef LETI_ESOFT_26_27_B6_CREATEDIAGNOSISREPORTCONTROLLER_H
#define LETI_ESOFT_26_27_B6_CREATEDIAGNOSISREPORTCONTROLLER_H

#include <list>
#include <memory>
#include <optional>
#include <string>
#include "domain/dto/ReportDTO.h"
#include "domain/dto/TestForDiagnosisDTO.h"
#include "domain/services/DiagnosisReportService.h"
#include "domain/shared/Result.h"

using namespace std;

class CreateDiagnosisReportController {
private:
    shared_ptr<DiagnosisReportService> service;

    shared_ptr<DiagnosisReportService> resolveService();

public:
    CreateDiagnosisReportController() = default;

    explicit CreateDiagnosisReportController(
        shared_ptr<DiagnosisReportService> service
    );

    list<TestForDiagnosisDTO> getTestsPendingDiagnosis();

    optional<TestForDiagnosisDTO> getTestDetails(const wstring &testId);

    Result createDiagnosisAndReport(const ReportDTO &dto);
};

#endif // LETI_ESOFT_26_27_B6_CREATEDIAGNOSISREPORTCONTROLLER_H