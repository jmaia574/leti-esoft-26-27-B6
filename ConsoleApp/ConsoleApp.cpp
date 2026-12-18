
//
// ConsoleApp.cpp
// UK Labs Management System
// US10 - Register Test Type
// US11 - Register Parameter
// US13 - List Employees by Role
// US14 - Register Clinical Analysis Laboratory
// US20 - Register Client
// US30 - Update Client Personal Data
// US50 - Record Test Results
// LETI-ESOFT 2026/2027 - Team B6
//

#include <iostream>
#include <string>
#include <optional>
#include <stdexcept>
#include <sstream>
#include <cmath>
#include <vector>

#include "domain/parameter/RegisterParameter.h"
#include "application/testType/RegisterTestTypeController.h"
#include "presentation/RegisterTestTypeView.h"
#include "domain/employee/EmployeeRepository.h"
#include "domain/employee/ListEmployeesByRole.h"
#include "domain/shared/StringUtils.h"
#include "application/App.h"
#include "domain/model/Client.h"
#include "domain/model/ClinicalAnalysisLaboratory.h"
#include "domain/model/RegisteredTest.h"
#include "domain/model/Sample.h"
#include "domain/parameter/Parameter.h"
#include "domain/testType/TestType.h"
#include "views/RegisterClinicalAnalysisLaboratoryView.h"
#include "views/RegisterClientView.h"
#include "views/UpdateClientDataView.h"
#include "views/RecordTestResultsView.h"

// =====================================================
// Shared Console Utilities
// =====================================================

bool readDouble(const std::wstring& prompt, double& value) {
    std::wcout << prompt;

    std::wstring input;

    if (!std::getline(std::wcin, input)) {
        return false;
    }

    std::wistringstream stream(input);
    stream >> value;

    if (stream.fail()) {
        return false;
    }

    stream >> std::ws;

    if (!stream.eof()) {
        return false;
    }

    return std::isfinite(value);
}

// =====================================================
// US11 - Register Parameter
// =====================================================

void registerParameter(RegisterParameter& service) {
    std::wstring ID;
    std::wstring name;
    std::wstring description;
    std::wstring metric;
    std::wstring option;

    std::wcout << L"\n===== US11 - REGISTER PARAMETER =====\n";

    std::wcout << L"ID: ";
    if (!std::getline(std::wcin, ID)) {
        return;
    }

    std::wcout << L"Name: ";
    if (!std::getline(std::wcin, name)) {
        return;
    }

    std::wcout << L"Description: ";
    if (!std::getline(std::wcin, description)) {
        return;
    }

    std::wcout << L"Metric: ";
    if (!std::getline(std::wcin, metric)) {
        return;
    }

    std::wcout << L"\nMetric type:\n";
    std::wcout << L"1 - Numeric\n";
    std::wcout << L"2 - Qualitative\n";
    std::wcout << L"Choose an option: ";

    if (!std::getline(std::wcin, option)) {
        return;
    }

    MetricType metricType;

    if (option == L"1") {
        metricType = MetricType::Numeric;
    } else if (option == L"2") {
        metricType = MetricType::Qualitative;
    } else {
        std::wcout << L"Invalid metric type.\n";
        return;
    }

    std::optional<double> minimum;
    std::optional<double> maximum;

    if (metricType == MetricType::Numeric) {
        std::wcout
            << L"\nNumeric parameters require both "
            << L"minimum and maximum reference values.\n";

        double minValue;
        double maxValue;

        if (!readDouble(L"Minimum reference value: ", minValue)) {
            std::wcout
                << L"\nRegistration failed: Invalid minimum reference value.\n";
            return;
        }

        if (!readDouble(L"Maximum reference value: ", maxValue)) {
            std::wcout
                << L"\nRegistration failed: Invalid maximum reference value.\n";
            return;
        }

        if (minValue > maxValue) {
            std::wcout
                << L"\nRegistration failed: Minimum reference value "
                << L"cannot exceed maximum reference value.\n";
            return;
        }

        minimum = minValue;
        maximum = maxValue;

    } else {
        std::wcout
            << L"\nQualitative metric selected. "
            << L"No numeric reference values required.\n";
    }

    try {
        bool success = service.execute(
            ID,
            name,
            description,
            metric,
            metricType,
            minimum,
            maximum
        );

        if (success) {
            std::wcout << L"\nParameter registered successfully!\n";
        } else {
            std::wcout << L"\nError: Parameter ID already exists.\n";
        }

    } catch (const std::invalid_argument& exception) {
        std::wcout << L"\nRegistration failed: ";

        const std::string message = exception.what();

        for (char character : message) {
            std::wcout << static_cast<wchar_t>(character);
        }

        std::wcout << L'\n';
    }
}

// =====================================================
// US10 - Register Test Type
// =====================================================

void registerTestType(RegisterTestTypeView& view) {
    view.show(std::wcin, std::wcout);
}

// =====================================================
// US13 - List Employees by Role
// =====================================================

void listEmployeesByRole(const ListEmployeesByRole& service) {
    std::wstring role;

    std::wcout << L"\n===== US13 - LIST EMPLOYEES BY ROLE =====\n";
    std::wcout << L"Enter employee role: ";

    if (!std::getline(std::wcin, role)) {
        return;
    }

    if (role.empty()) {
        std::wcout
            << L"\nError: Employee role cannot be empty.\n";
        return;
    }

    std::vector<Employee> employees = service.execute(role);

    if (employees.empty()) {
        std::wcout
            << L"\nNo employees found for the selected role.\n";
        return;
    }

    std::wcout << L"\n===== EMPLOYEES =====\n";
    std::wcout << L"Role: " << role << L"\n";
    std::wcout << L"Total employees: " << employees.size() << L"\n";

    for (const Employee& employee : employees) {
        std::wcout << L"\n-----------------------------\n";
        std::wcout << L"ID: " << employee.getID() << L"\n";
        std::wcout << L"Name: " << employee.getName() << L"\n";
        std::wcout << L"Role: " << employee.getRole() << L"\n";
    }

    std::wcout << L"-----------------------------\n";
}

// =====================================================
// Administrator Menu
// =====================================================

void showAdministratorMenu(
    RegisterTestTypeView& registerTestTypeView,
    RegisterParameter& registerParameterService,
    const ListEmployeesByRole& listEmployeesService
) {
    std::wstring option;

    do {
        std::wcout << L"\n===== ADMINISTRATOR MENU =====\n";
        std::wcout << L"1 - Register Test Type (US10)\n";
        std::wcout << L"2 - Register Parameter (US11)\n";
        std::wcout << L"3 - List Employees by Role (US13)\n";
        std::wcout << L"4 - Register Clinical Analysis Laboratory (US14)\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {
            registerTestType(registerTestTypeView);

        } else if (option == L"2") {
            registerParameter(registerParameterService);

        } else if (option == L"3") {
            listEmployeesByRole(listEmployeesService);

        } else if (option == L"4") {
            RegisterClinicalAnalysisLaboratoryView view;
            view.show();

        } else if (option != L"0") {
            std::wcout << L"Invalid option.\n";
        }

    } while (option != L"0");
}

// =====================================================
// US20 - Laboratory Receptionist Menu
// =====================================================

void showReceptionistMenu() {
    std::wstring option;

    do {
        std::wcout
            << L"\n===== LABORATORY RECEPTIONIST MENU =====\n";
        std::wcout << L"1 - Register a Client (US20)\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {
            RegisterClientView view;
            view.show();

        } else if (option != L"0") {
            std::wcout << L"Invalid option.\n";
        }

    } while (option != L"0");
}

// =====================================================
// US30 - Client Menu
// =====================================================
//
// Client authentication is simulated through the
// Citizen Card Number for the console prototype.
//
// In a production system, the authenticated Client ID
// must come from a trusted authentication mechanism.
//
// =====================================================

void showClientMenu() {
    std::wcout
        << L"\n===== CLIENT AUTHENTICATION (SIMULATED) =====\n";

    std::wcout << L"Enter your Citizen Card Number: ";

    std::wstring citizenCardNumber;

    if (!std::getline(std::wcin, citizenCardNumber)) {
        return;
    }

    citizenCardNumber =
        StringUtils::trim(citizenCardNumber);

    if (citizenCardNumber.empty()) {
        std::wcout
            << L"Error: Citizen Card Number cannot be empty.\n";
        return;
    }

    std::wstring option;

    do {
        std::wcout << L"\n===== CLIENT MENU =====\n";
        std::wcout
            << L"1 - Update My Personal Data (US30)\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {
            UpdateClientDataView view(citizenCardNumber);
            view.show();

        } else if (option != L"0") {
            std::wcout << L"Invalid option.\n";
        }

    } while (option != L"0");
}

// =====================================================
// US50 - Clinical Chemistry Technologist Menu
// =====================================================

void seedDemoTestsForUS50() {
    auto analysisService = App::getInstance().getChemicalAnalysisService();

    auto demoClient = std::make_shared<Client>(
        L"Alice Johnson",
        L"12345678",
        L"1234567890",
        L"1995-06-15",
        L"Female",
        L"987654321",
        L"447911123456",
        L"alice.johnson@uklabs.co.uk"
    );
    auto demoLab = std::make_shared<ClinicalAnalysisLaboratory>(
        L"LAB01",
        L"123 Oxford Street, London",
        L"02079460123",
        L"london@uklabs.co.uk",
        L"08:00",
        L"18:00"
    );

    auto bloodType = std::make_shared<TestType>(L"1001", L"NHS01", L"Venous blood draw");
    auto rbc = std::make_shared<Parameter>(
        L"RBC01", L"Red Blood Cells", L"Erythrocyte count", L"10^12/L",
        MetricType::Numeric, 4.2, 5.4
    );
    auto wbc = std::make_shared<Parameter>(
        L"WBC01", L"White Blood Cells", L"Leukocyte count", L"10^9/L",
        MetricType::Numeric, 4.0, 11.0
    );
    auto plt = std::make_shared<Parameter>(
        L"PLT01", L"Platelets", L"Thrombocyte count", L"10^9/L",
        MetricType::Numeric, 150.0, 400.0
    );

    auto bloodTest = std::make_shared<RegisteredTest>(
        L"TST-BLOOD-001",
        demoClient,
        demoLab,
        bloodType,
        std::list<std::shared_ptr<Parameter>>{rbc, wbc, plt},
        L"2026-12-01",
        L"2026-12-02"
    );
    bloodTest->addSample(std::make_shared<Sample>(L"SMP-BLOOD-001"));
    bloodTest->addSample(std::make_shared<Sample>(L"SMP-BLOOD-002"));

    auto covidType = std::make_shared<TestType>(L"2001", L"NHS02", L"Nasopharyngeal swab");
    auto covidParam = std::make_shared<Parameter>(
        L"COV19", L"COVID-19 Qualitative", L"SARS-CoV-2 detection", L"Qualitative",
        MetricType::Qualitative
    );
    auto covidTest = std::make_shared<RegisteredTest>(
        L"TST-COVID-001",
        demoClient,
        demoLab,
        covidType,
        std::list<std::shared_ptr<Parameter>>{covidParam},
        L"2026-12-01",
        L"2026-12-02"
    );
    covidTest->addSample(std::make_shared<Sample>(L"SMP-COVID-001"));

    Result r1 = analysisService->registerTest(bloodTest);
    Result r2 = analysisService->registerTest(covidTest);

    std::wcout << L"\n===== DEMO TESTS FOR US50 =====\n";
    if (r1.isOK() || r2.isOK()) {
        std::wcout << L"Demo tests loaded successfully into the repository!\n";
    } else {
        std::wcout << L"Demo tests are already loaded in the repository.\n";
    }
    std::wcout << L"  1) Blood Test (TST-BLOOD-001) - Barcodes: SMP-BLOOD-001, SMP-BLOOD-002 (Numeric: RBC01, WBC01, PLT01)\n";
    std::wcout << L"  2) COVID-19 Test (TST-COVID-001) - Barcode: SMP-COVID-001 (Qualitative: COV19)\n";
    std::wcout << L"  Sample Collection Date: 2026-12-02\n";
}

void showClinicalChemistryTechnologistMenu() {
    std::wstring option;

    do {
        std::wcout
            << L"\n===== CLINICAL CHEMISTRY TECHNOLOGIST MENU =====\n";
        std::wcout << L"1 - Record Test Results (US50)\n";
        std::wcout << L"2 - Load Sample Demo Tests (for US50 demonstration)\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {
            RecordTestResultsView view;
            view.show();

        } else if (option == L"2") {
            seedDemoTestsForUS50();

        } else if (option != L"0") {
            std::wcout << L"Invalid option.\n";
        }

    } while (option != L"0");
}

// =====================================================
// Main Application
// =====================================================

int main() {

    // US10 - Test Type Registration

    RegisterTestTypeController registerTestTypeController;

    RegisterTestTypeView registerTestTypeView(
        registerTestTypeController
    );

    // US11 - Parameter Registration

    ParameterRepository parameterRepository;

    RegisterParameter registerParameterService(
        parameterRepository
    );

    // US13 - Employee Consultation

    EmployeeRepository employeeRepository;

    ListEmployeesByRole listEmployeesService(
        employeeRepository
    );

    std::wstring option;

    do {
        std::wcout
            << L"\n========== UKLABSMS CONSOLE APP ==========\n";

        std::wcout
            << L"Simulated authentication - select your role:\n";

        std::wcout
            << L"1 - Administrator (US10, US11, US13, US14)\n";

        std::wcout
            << L"2 - Laboratory Receptionist (US20)\n";

        std::wcout
            << L"3 - Client (US30)\n";

        std::wcout
            << L"4 - Clinical Chemistry Technologist (US50)\n";

        std::wcout << L"0 - Exit\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {

            showAdministratorMenu(
                registerTestTypeView,
                registerParameterService,
                listEmployeesService
            );

        } else if (option == L"2") {

            showReceptionistMenu();

        } else if (option == L"3") {

            showClientMenu();

        } else if (option == L"4") {

            showClinicalChemistryTechnologistMenu();

        } else if (option == L"0") {

            std::wcout << L"Exiting application...\n";

        } else {

            std::wcout << L"Invalid option.";
            std::wcout << L"\n";
        }

    } while (option != L"0");

    return 0;
}
