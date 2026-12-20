#include "application/Bootstrap.h"
#include "domain/dto/RegisteredTestDTO.h"
#include "domain/model/ParameterResult.h"
#include <stdexcept>

namespace {
    void ensureSaved(const Result &result, const char *message) {
        if (result.isNOK()) {
            throw std::runtime_error(message);
        }
    }
}

void Bootstrap::load(ParameterRepository &parameters,
                     ClientService &clients,
                     ClinicalAnalysisLaboratoryService &laboratories,
                     TestTypeService &testTypes) {
    // US11 - Registered parameters (synthetic demonstration data).
    auto rbc = make_shared<Parameter>(L"RBC01", L"Red Blood Cells",
        L"Red blood cell count", L"10^12/L", MetricType::Numeric, 4.2, 5.9);
    auto wbc = make_shared<Parameter>(L"WBC01", L"White Blood Cells",
        L"White blood cell count", L"10^9/L", MetricType::Numeric, 4.0, 11.0);
    auto plt = make_shared<Parameter>(L"PLT01", L"Platelets",
        L"Platelet count", L"10^9/L", MetricType::Numeric, 150.0, 450.0);
    auto cov = make_shared<Parameter>(L"COV01", L"SARS-CoV-2",
        L"Virus detection", L"Positive/Negative", MetricType::Qualitative);

    for (const auto &parameter : {rbc, wbc, plt, cov}) {
        if (!parameters.add(parameter)) {
            throw std::runtime_error("Failed to bootstrap parameter.");
        }
    }

    // US10 - Registered test types and their configured parameters.
    auto blood = make_shared<TestType>(L"0001", L"NH001", L"Blood collection",
        list<shared_ptr<TestTypeParameter>>{
            make_shared<TestTypeParameter>(rbc),
            make_shared<TestTypeParameter>(wbc),
            make_shared<TestTypeParameter>(plt)
        });
    auto covid = make_shared<TestType>(L"0002", L"NH002", L"Swab collection",
        list<shared_ptr<TestTypeParameter>>{make_shared<TestTypeParameter>(cov)});

    ensureSaved(testTypes.save(blood), "Failed to bootstrap blood test type.");
    ensureSaved(testTypes.save(covid), "Failed to bootstrap swab test type.");

    // US14 - Registered clinical analysis laboratories.
    ensureSaved(laboratories.addOrUpdate(laboratories.create(
        ClinicalAnalysisLaboratoryDTO(L"LAB01", L"London - Demo laboratory 1",
            L"02079460901", L"lab01@example.com", L"08:00", L"18:00"))),
        "Failed to bootstrap laboratory LAB01.");
    ensureSaved(laboratories.addOrUpdate(laboratories.create(
        ClinicalAnalysisLaboratoryDTO(L"LAB02", L"Manchester - Demo laboratory 2",
            L"02079460902", L"lab02@example.com", L"09:00", L"17:00"))),
        "Failed to bootstrap laboratory LAB02.");

    // US20 - Registered clients.
    ensureSaved(clients.addOrUpdate(clients.create(
        ClientDTO(L"John Doe", L"12345678", L"1234567890", L"1992-04-10",
            L"Male", L"987654321", L"447700900001", L"john.doe@example.com"))),
        "Failed to bootstrap first client.");
    ensureSaved(clients.addOrUpdate(clients.create(
        ClientDTO(L"Jane Smith", L"87654321", L"0987654321", L"1988-09-15",
            L"Female", L"123456789", L"447700900002", L"jane.smith@example.com"))),
        "Failed to bootstrap second client.");
}

void Bootstrap::loadEmployees(EmployeeRepository &employees) {
    // The simulated MLT-LAB01 and MLT-LAB02 sessions refer to this employee.
    if (!employees.add(Employee(L"MLT01", L"Alex Morgan",
                                L"MEDICAL_LAB_TECHNICIAN"))) {
        throw std::runtime_error("Failed to bootstrap medical lab technician.");
    }
}

void Bootstrap::loadSampledTestsForUS50(RegisteredTestService &registeredTests) {
    // US21 / US40 -> US50: multi-sample blood test awaiting chemical analysis results.
    auto bloodTest = registeredTests.create(RegisteredTestDTO(
        L"12345678",
        L"LAB01",
        L"0001",
        {L"RBC01", L"WBC01", L"PLT01"},
        L"2026-12-16",
        L"2026-12-17"
    ));
    if (bloodTest->recordSamples({L"SMP-BLOOD-001", L"SMP-BLOOD-002"}, L"MLT01").isNOK()) {
        throw std::runtime_error("Failed to record demo blood samples for US50.");
    }
    ensureSaved(registeredTests.save(bloodTest),
        "Failed to bootstrap demo blood test for US50.");

    // US21 / US40 -> US50: single-sample qualitative COVID-19 test awaiting chemical analysis results.
    auto covidTest = registeredTests.create(RegisteredTestDTO(
        L"87654321",
        L"LAB02",
        L"0002",
        {L"COV01"},
        L"2026-12-16",
        L"2026-12-17"
    ));
    if (covidTest->recordSamples({L"SMP-COVID-001"}, L"MLT01").isNOK()) {
        throw std::runtime_error("Failed to record demo COVID-19 sample for US50.");
    }
    ensureSaved(registeredTests.save(covidTest),
        "Failed to bootstrap demo COVID-19 test for US50.");
}

void Bootstrap::loadAnalyzedTestsForUS60(RegisteredTestService &registeredTests) {
    // US21 / US40 / US50 -> US60: analyzed blood test pending specialist diagnosis.
    auto analyzedTest = registeredTests.create(RegisteredTestDTO(
        L"12345678",
        L"LAB01",
        L"0001",
        {L"RBC01", L"WBC01", L"PLT01"},
        L"2026-12-16",
        L"2026-12-17"
    ));

    if (analyzedTest->recordSamples({L"SEED-US60-001"}, L"MLT01").isNOK()) {
        throw std::runtime_error("Failed to record demo sample for US60 test.");
    }

    analyzedTest->addParameterResult(ParameterResult(
        L"RBC01", L"Red Blood Cells", L"4.8", L"10^12/L", L"4.2 - 5.9", L"2026-12-17 14:30"
    ));
    analyzedTest->addParameterResult(ParameterResult(
        L"WBC01", L"White Blood Cells", L"12.4", L"10^9/L", L"4.0 - 11.0", L"2026-12-17 14:32"
    ));
    analyzedTest->addParameterResult(ParameterResult(
        L"PLT01", L"Platelets", L"240", L"10^9/L", L"150.0 - 450.0", L"2026-12-17 14:35"
    ));

    ensureSaved(registeredTests.save(analyzedTest),
        "Failed to bootstrap demo analyzed test for US60.");
}