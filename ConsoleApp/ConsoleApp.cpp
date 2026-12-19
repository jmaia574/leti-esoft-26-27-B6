//
// ConsoleApp.cpp
// UK Labs Management System
// US11 - Register Parameter
// US13 - List Employees by Role
// US14 - Register Clinical Analysis Laboratory
// US20 - Register Client
// US21 - Register Test
// US30 - Update Client Personal Data
// US40 - Record Samples
// US31 - View Test History and Results
// US60 - Make Diagnosis and Write Report
// LETI-ESOFT 2026/2027 - Team B6
//

#include <iostream>
#include <string>
#include <optional>
#include <stdexcept>
#include <sstream>
#include <cmath>
#include <vector>

#include "application/App.h"
#include "application/Bootstrap.h"
#include "domain/dto/RegisteredTestDTO.h"
#include "domain/model/ParameterResult.h"
#include "domain/model/Report.h"
#include "domain/parameter/RegisterParameter.h"
#include "domain/employee/EmployeeRepository.h"
#include "domain/employee/ListEmployeesByRole.h"
#include "domain/shared/StringUtils.h"
#include "views/RegisterClinicalAnalysisLaboratoryView.h"
#include "views/RegisterClientView.h"
#include "views/RegisterTestView.h"
#include "views/UpdateClientDataView.h"
#include "views/RecordSamplesView.h"
#include "views/ViewTestHistoryView.h"
#include "views/CreateDiagnosisReportView.h"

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
// US60 - Demo Seed for Analyzed Test Pending Diagnosis
// =====================================================

void seedDemoAnalyzedTestForUS60() {
    auto &app = App::getInstance();
    auto testService = app.getRegisteredTestService();

    auto demoTest = testService->create(RegisteredTestDTO(
        L"12345678",
        L"LAB01",
        L"0001",
        {L"RBC01", L"WBC01", L"PLT01"},
        L"2026-12-16",
        L"2026-12-17"
    ));

    demoTest->addParameterResult(ParameterResult(
        L"RBC01", L"Red Blood Cells", L"4.8", L"10^12/L", L"4.2 - 5.9", L"2026-12-17 14:30"
    ));
    demoTest->addParameterResult(ParameterResult(
        L"WBC01", L"White Blood Cells", L"12.4", L"10^9/L", L"4.0 - 11.0", L"2026-12-17 14:32"
    ));
    demoTest->addParameterResult(ParameterResult(
        L"PLT01", L"Platelets", L"240", L"10^9/L", L"150.0 - 450.0", L"2026-12-17 14:35"
    ));

    if (testService->save(demoTest).isNOK()) {
        throw std::runtime_error("Failed to seed demo analyzed test for US60.");
    }
}

// =====================================================
// US31 - Demo Seed for Completed Tests with Reports
// =====================================================

void seedDemoCompletedTestsForUS31() {
    auto &app = App::getInstance();
    auto testService = app.getRegisteredTestService();

    // Older completed blood test (numeric parameters with defined reference values)
    auto olderBloodTest = testService->create(RegisteredTestDTO(
        L"12345678",
        L"LAB01",
        L"0001",
        {L"RBC01", L"WBC01", L"PLT01"},
        L"2026-12-09",
        L"2026-12-10"
    ));
    if (olderBloodTest->recordSamples({L"SEED-US31-001"}, L"MLT01").isNOK()) {
        throw std::runtime_error("Failed to record demo sample for older US31 test.");
    }
    olderBloodTest->addParameterResult(ParameterResult(
        L"RBC01", L"Red Blood Cells", L"4.9", L"10^12/L", L"4.2 - 5.9", L"2026-12-10 11:00"
    ));
    olderBloodTest->addParameterResult(ParameterResult(
        L"WBC01", L"White Blood Cells", L"6.8", L"10^9/L", L"4.0 - 11.0", L"2026-12-10 11:05"
    ));
    olderBloodTest->addParameterResult(ParameterResult(
        L"PLT01", L"Platelets", L"255", L"10^9/L", L"150.0 - 450.0", L"2026-12-10 11:10"
    ));
    if (olderBloodTest->assignReport(make_shared<Report>(
            L"Normal blood panel",
            L"All measured hematology parameters are within reference ranges.",
            L"2026-12-11 09:15")).isNOK() ||
        testService->save(olderBloodTest).isNOK()) {
        throw std::runtime_error("Failed to seed older completed test for US31.");
    }

    // More recent completed COVID test (qualitative parameter without reference range)
    auto recentCovidTest = testService->create(RegisteredTestDTO(
        L"12345678",
        L"LAB02",
        L"0002",
        {L"COV01"},
        L"2026-12-14",
        L"2026-12-15"
    ));
    if (recentCovidTest->recordSamples({L"SEED-US31-002"}, L"MLT01").isNOK()) {
        throw std::runtime_error("Failed to record demo sample for recent US31 test.");
    }
    recentCovidTest->addParameterResult(ParameterResult(
        L"COV01", L"SARS-CoV-2", L"Negative", L"Positive/Negative", L"", L"2026-12-15 15:20"
    ));
    if (recentCovidTest->assignReport(make_shared<Report>(
            L"SARS-CoV-2 not detected",
            L"Qualitative swab analysis shows no evidence of SARS-CoV-2 infection.",
            L"2026-12-15 16:40")).isNOK() ||
        testService->save(recentCovidTest).isNOK()) {
        throw std::runtime_error("Failed to seed recent completed test for US31.");
    }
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
    RegisterParameter& registerParameterService,
    const ListEmployeesByRole& listEmployeesService
) {
    std::wstring option;

    do {
        std::wcout << L"\n===== ADMINISTRATOR MENU =====\n";
        std::wcout << L"1 - Register Clinical Analysis Laboratory (US14)\n";
        std::wcout << L"2 - Register Parameter (US11)\n";
        std::wcout << L"3 - List Employees by Role (US13)\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {
            RegisterClinicalAnalysisLaboratoryView view;
            view.show();

        } else if (option == L"2") {
            registerParameter(registerParameterService);

        } else if (option == L"3") {
            listEmployeesByRole(listEmployeesService);

        } else if (option != L"0") {
            std::wcout << L"Invalid option.\n";
        }

    } while (option != L"0");
}

// =====================================================
// US20 and US21 - Laboratory Receptionist Menu
// =====================================================

void showReceptionistMenu() {
    std::wstring option;

    do {
        std::wcout
            << L"\n===== LABORATORY RECEPTIONIST MENU =====\n";
        std::wcout << L"1 - Register a Client (US20)\n";
        std::wcout << L"2 - Register a Test (US21)\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {
            RegisterClientView view(L"RECEPTIONIST");
            view.show();

        } else if (option == L"2") {
            RegisterTestView view(L"RECEPTIONIST");
            view.show();

        } else if (option != L"0") {
            std::wcout << L"Invalid option.\n";
        }

    } while (option != L"0");
}

// =====================================================
// US30 and US31 - Client Menu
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
        std::wcout
            << L"2 - View My Test History and Results (US31)\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {
            UpdateClientDataView view(citizenCardNumber);
            view.show();

        } else if (option == L"2") {
            ViewTestHistoryView view(citizenCardNumber);
            view.show();

        } else if (option != L"0") {
            std::wcout << L"Invalid option.\n";
        }

    } while (option != L"0");
}

// =====================================================
// US40 - Medical Lab Technician Menu
// =====================================================

void showMedicalLabTechnicianMenu() {
    std::wstring option;
    std::wstring userToken;
    std::wstring laboratoryCode;

    // Choose a fixed simulated session, not editable registration data.
    do {
        std::wcout << L"\n===== MEDICAL LAB TECHNICIAN AUTHENTICATION (SIMULATED) =====\n";
        std::wcout << L"1 - LAB01 - London\n";
        std::wcout << L"2 - LAB02 - Manchester\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";
        if (!std::getline(std::wcin, option)) return;
        option = StringUtils::trim(option);

        if (option == L"0") return;
        if (option == L"1") {
            userToken = L"MLT-LAB01";
            laboratoryCode = L"LAB01";
        } else if (option == L"2") {
            userToken = L"MLT-LAB02";
            laboratoryCode = L"LAB02";
        } else {
            std::wcout << L"Invalid option.\n";
        }
    } while (userToken.empty());

    do {
        std::wcout << L"\n===== MEDICAL LAB TECHNICIAN MENU =====\n";
        std::wcout << L"Current laboratory: " << laboratoryCode << L"\n";
        std::wcout << L"1 - Record Samples (US40)\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";
        if (!std::getline(std::wcin, option)) return;
        option = StringUtils::trim(option);

        if (option == L"1") {
            RecordSamplesView view(userToken);
            view.show();
        } else if (option != L"0") {
            std::wcout << L"Invalid option.\n";
        }
    } while (option != L"0");
}

// =====================================================
// Main Application
// US60 - Specialist Doctor Menu
// =====================================================

void showSpecialistDoctorMenu() {
    std::wstring option;

    do {
        std::wcout << L"\n===== SPECIALIST DOCTOR MENU =====\n";
        std::wcout << L"1 - Make Diagnosis and Write Report (US60)\n";
        std::wcout << L"0 - Return\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {
            CreateDiagnosisReportView view;
            view.show();

        } else if (option != L"0") {
            std::wcout << L"Invalid option.\n";
        }

    } while (option != L"0");
}

// =====================================================
// Main Application
// =====================================================

int main() {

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

    // Load demonstration data once using the same repositories as the controllers.
    try {
        auto &app = App::getInstance();
        auto clients = app.getClientService();
        auto laboratories = app.getClinicalAnalysisLaboratoryService();
        auto testTypes = app.getTestTypeService();
        Bootstrap::load(parameterRepository, *clients, *laboratories, *testTypes);
        Bootstrap::loadEmployees(employeeRepository);
        seedDemoAnalyzedTestForUS60();
        seedDemoCompletedTestsForUS31();
    } catch (const std::exception &exception) {
        std::cerr << "Application initialization failed: " << exception.what() << '\n';
        return 1;
    }

    std::wstring option;

    do {
        std::wcout
            << L"\n========== UKLABSMS CONSOLE APP ==========\n";

        std::wcout
            << L"Simulated authentication - select your role:\n";

        std::wcout
            << L"1 - Administrator (US11, US13, US14)\n";

        std::wcout
            << L"2 - Laboratory Receptionist (US20, US21)\n";

        std::wcout
            << L"3 - Client (US30, US31)\n";
            
        std::wcout
            << L"4 - Medical Lab Technician (US40)\n";
            
        std::wcout
            << L"5 - Specialist Doctor (US60)\n";

        std::wcout << L"0 - Exit\n";
        std::wcout << L"Choose an option: ";

        if (!std::getline(std::wcin, option)) {
            break;
        }

        option = StringUtils::trim(option);

        if (option == L"1") {

            showAdministratorMenu(
                registerParameterService,
                listEmployeesService
            );

        } else if (option == L"2") {

            showReceptionistMenu();

        } else if (option == L"3") {

            showClientMenu();

        } else if (option == L"4") {

            showMedicalLabTechnicianMenu();

        } else if (option == L"5") {

            showSpecialistDoctorMenu();

        } 
        else if (option == L"0") {

            std::wcout << L"Exiting application...\n";

        } else {

            std::wcout << L"Invalid option.";
            std::wcout << L"\n";
        }

    } while (option != L"0");

    return 0;
}