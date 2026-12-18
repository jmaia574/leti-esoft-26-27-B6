#ifndef LETI_ESOFT_26_27_B6_DIAGNOSISREPORTMAPPER_H
#define LETI_ESOFT_26_27_B6_DIAGNOSISREPORTMAPPER_H

#include <memory>
#include <string>
#include "domain/dto/ReportDTO.h"
#include "domain/dto/TestForDiagnosisDTO.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Report.h"

using namespace std;

class DiagnosisReportMapper {
public:
    static TestForDiagnosisDTO toTestForDiagnosisDTO(
        const shared_ptr<RegisteredTest> &test
    );

    static shared_ptr<Report> toReportModel(const ReportDTO &dto);

    static ReportDTO toReportDTO(const wstring &testId,
                                 const shared_ptr<Report> &report);
};

#endif // LETI_ESOFT_26_27_B6_DIAGNOSISREPORTMAPPER_H