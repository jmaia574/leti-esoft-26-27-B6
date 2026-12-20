#ifndef LETI_ESOFT_26_27_B6_BOOTSTRAP_H
#define LETI_ESOFT_26_27_B6_BOOTSTRAP_H

#include "domain/parameter/ParameterRepository.h"
#include "domain/employee/EmployeeRepository.h"
#include "domain/services/ClientService.h"
#include "domain/services/ClinicalAnalysisLaboratoryService.h"
#include "domain/services/RegisteredTestService.h"
#include "domain/services/TestTypeService.h"

class Bootstrap {
public:
    // Load demonstration data once, into the application's initial repositories.
    static void load(ParameterRepository &parameters,
                     ClientService &clients,
                     ClinicalAnalysisLaboratoryService &laboratories,
                     TestTypeService &testTypes);

    static void loadEmployees(EmployeeRepository &employees);

    static void loadSampledTestsForUS50(RegisteredTestService &registeredTests);

    static void loadAnalyzedTestsForUS60(RegisteredTestService &registeredTests);
};

#endif // LETI_ESOFT_26_27_B6_BOOTSTRAP_H