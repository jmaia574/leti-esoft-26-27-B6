# System Documentation and User-Story Integration

This folder contains requirements engineering, object-oriented analysis, and design artifacts for UKLabsMS. The global artifacts describe the wider business scope; the Sprint 2 (`US10`-`US13`), Sprint 3 (`US14`, `US20`, `US21`, `US30`), and Sprint 4 (`US31`, `US40`, `US50`, `US60`) stories refine selected capabilities.

## 1. Documentation Map

| Artifact | Purpose |
|:---|:---|
| [Global artifacts](global-artifacts/README.md) | Shared vocabulary, supplementary requirements, use cases, and conceptual Domain Model |
| [US10 - Register a Test Type](US10/US10.md) | Registers Test Type catalog data |
| [US11 - Register a Parameter](US11/US11.md) | Registers measurable Parameters and metric-dependent reference values |
| [US12 - Register an Employee](US12/US12.md) | Defines employee registration and the complete shared Employee model |
| [US13 - List Employees by Role](US13/US13.md) | Consults the employees registered through the shared Employee repository |
| [US14 - Register a Clinical Analysis Laboratory](US14/US14.md) | Registers Clinical Analysis Laboratories with operating hours and unique contact channels |
| [App Initialization](AppInit/AppInit.md) | Describes Singleton `App` initialization, `config.ini` reading, and Abstract Factory repository setup |
| [US20 - Register a Client](US20/US20.md) | Registers clients with unique Citizen Card, NHS, and TIF identifiers using DTO, Mapper, Service, and Repository patterns |
| [US21 - Register a Prescribed Test](US21/US21.md) | Registers prescribed tests for registered clients associated with a selected laboratory, test type, and parameters |
| [US30 - Update Client Personal Data](US30/US30.md) | Allows registered clients to view and update editable personal data while keeping official identifiers read-only |
| [US31 - View Test History and Results](US31/US31.md) | Allows authenticated clients to list completed tests ordered by most recent sample collection date and select one to view parameter results (with reference values when defined) and the Specialist Doctor diagnosis report |
| [US40 - Record Samples](US40/US40.md) | Allows a Medical Lab Technician to record collected biological samples with automatically generated barcodes for eligible registered tests |
| [US50 - Record Test Results](US50/US50.md) | Identifies registered tests by sample barcode and records validated chemical analysis parameter results framed within reference values |
| [US60 - Make Diagnosis and Write Report](US60/US60.md) | Allows a Specialist Doctor to review recorded chemical analysis results, establish a diagnosis, write a report, and notify the Client |

Each user-story folder contains its Markdown document, PlantUML sources under `puml/`, and matching SVG exports under `svg/` (SSD, DM, SD, and CD diagrams).

## 2. Scope and Requirement Origins

The [global use-case documentation](global-artifacts/use-case-diagram.md) uses team identifiers `UC01`-`UC13` for the business capabilities. These are not aliases for the sprint story numbers. In particular, `UC12` is View Test Results and Report (whereas `US12` is Register an Employee), and `UC13` is Update Personal Data (whereas `US13` is List Employees by Role).

The acceptance criteria classified as official in US10-US12 are retained from the supplied story documents. US13 does not contain a verified official acceptance-criteria list; its criteria remain team proposals. The assignment and forum records are referenced sources, but their complete original text is not included in this package. A design decision, existing implementation behavior, or proposed verification must not be presented as a new stakeholder requirement.

## 3. Shared Domain and Dependencies

| Stories | Shared concepts and required relationship | Dependency direction |
|:---|:---|:---|
| US10 and US11 | One `TestType` catalog and one `Parameter` catalog; `TestTypeParameter` links a Test Type to an existing Parameter. Numeric reference ranges follow the US11 rules. | Registering either catalog entry does not require the other. Establishing their association is a separate configuration responsibility, currently not implemented. |
| US12 and US13 | One `Employee` model, one assigned `Role` per Employee, and one `EmployeeRepository` instance for the session. | US12 supplies employees for a non-empty US13 result. US13 can still consult an empty repository. |
| US10-US13 | Administrator actor, English terminology, ConsoleApp, and cross-cutting authentication requirement | Shared application context; catalog registration is not a prerequisite for employee registration or consultation. |
| US14, US20, US21, US30 | Shared Sprint 3 architecture: Singleton `App`, `config.ini` via `ConfigFileReader`, `RepositoryFactory` / `MemoryRepositoryFactory`, `Entity`/`EntityId`, DTO, Mapper, Service, and Repository abstractions (`AuthController` and `BaseAuthView` in US21 and US30; `BaseView` in US14 and US20) | US20 registers the `Client` records that US30 updates and US21 associates with tests; US14 registers the `ClinicalAnalysisLaboratory` records selected in US21 through the same `RepositoryFactory`. |
| US31, US40, US50, US60 | Shared `RegisteredTest`, `Sample`, `ParameterResult`, `Report`, `Diagnosis`, `RegisteredTestRepository`, `RegisteredTestService`, `ChemicalAnalysisService`, `DiagnosisReportService`, and `Bootstrap` over Singleton `App` and `RepositoryFactory` | End-to-end Sprint 4 pipeline: US21 registers tests, US40 records samples with barcodes, US50 locates tests by any sample barcode and records validated `ParameterResult` entries with reference-range framing, US60 diagnoses completed tests and notifies the Client, and US31 displays completed test history and reports. |

The global Domain Model permits a Test Type to have no parameter associations while being configured. This is a modeling decision supporting independent registration. Before a Test Type is used in a Registered Test, its associations must identify the prescribed parameters; this is a derived domain constraint. Neither statement implies that the association workflow already exists in the prototype.

The general Employee and Role concepts cover administrative employee records. The named professional participants in the clinical workflow retain their responsibilities; the accepted role catalog and its exact mapping to those names still require confirmation.

## 4. Shared Employee Design Contract

This is the common target design used by the US12 and US13 diagrams and documents. It is not a description of an already completed implementation.

| Component | Contract |
|:---|:---|
| Employee | `ID : int`, name, phone number, e-mail address, and one role. `getID()` exposes the numeric ID. |
| SpecialistDoctor | Specializes `Employee` (`Employee <|-- SpecialistDoctor`), adding the mandatory `doctorIndexNumber` attribute and `getDoctorIndexNumber()`. |
| EmployeeRepository | One in-memory employee collection for the session; `getNextID()`, `existsByID(ID)`, `existsByPhoneNumber(...)`, `existsByEmailAddress(...)`, `add(employee)`, `findByRole(role)`, and `count()`. |
| ID sequence | Starts at 1 for an initially empty repository and advances after successful insertion. Preserving the sequence after rejection is a team proposal recorded in US12. |
| RegisterEmployee | Receives the shared repository and returns `std::optional<int>` from `execute(...)`: the assigned ID on success or no value on rejection. |
| ListEmployeesByRole | Receives a constant reference to that same repository. `execute(role) const` returns `std::vector<Employee>` from `findByRole(role)` without changing stored records. |
| ConsoleApp | Keeps the repository alive for both operations, displays the registration ID, and displays matching employees and the size of the returned collection. |
| Role matching | Both operations use the same role representation. The existing query is exact and case-sensitive; any catalog or normalization must be coordinated across both stories. |

US13 displays ID, name, and role as a proposed output subset. The shared entity still retains the contact information and conditional Doctor Index Number required by US12.

## 5. Implementation Status

The full project (`Core`, `ConsoleApp`, and `CoreTests`) builds cleanly with CMake, Ninja, and MinGW g++ 13.1 (C++17), with **135 / 135 automated GoogleTest/GoogleMock tests passing** across 32 test suites. The earlier Sprint 2 `Employee::getCode()` / `getID()` mismatch and Windows locale fallback issues have been resolved.

| Area | Present in the repository | Remaining integration or verification |
|:---|:---|:---|
| US10 | Requirements, OO analysis, design diagrams, and shared `TestType` domain/repository/service loaded via `Bootstrap` (`0001`, `0002`) | Standalone Sprint 2 UI/controller/tests removed; catalog Test Types are loaded via `Bootstrap` for `US21`, `US31`, `US50`, and `US60`. |
| US11 | Requirements, OO analysis, design diagrams, and shared `Parameter` / `ParameterRepository` loaded via `Bootstrap` (`RBC01`, `WBC01`, `PLT01`, `COV01`) | Standalone Sprint 2 `RegisterParameter`, console option, and tests removed; catalog Parameters are loaded via `Bootstrap` for `US21`, `US31`, `US50`, and `US60`. |
| US12 | Registration requirements and target design | `RegisterEmployee`, sequential numeric ID, console option, and US12 tests remain pending. |
| US13 | `Employee`, `EmployeeRepository`, `ListEmployeesByRole`, console option, and 12 passing employee tests | Full US12-to-US13 integrated workflow depends on US12 registration implementation. |
| US14 | `ClinicalAnalysisLaboratory`, `ClinicalAnalysisLaboratoryId`, DTO/Mapper, Service, Repository/MemoryRepository, Controller, View, console option, and 18 passing GoogleTest/GoogleMock tests | Ready for relational database repository plugging via `RepositoryFactory`. |
| US20 | `Client`, `ClientId`, `ClientDTO`, `ClientMapper`, `ClientService`, `ClientRepository`, `MemoryClientRepository`, `RegisterClientController`, `RegisterClientView`, console option, and 18 diverse passing GoogleTest/GoogleMock tests | Ready for relational database repository plugging via `RepositoryFactory` and consumed by US21 and US30. |
| US21 | `RegisteredTest`, `RegisteredTestId`, `TestTypeParameter`, DTO/Mapper, `TestTypeService`, `RegisteredTestService`, `RegisteredTestRepository` / `MemoryRegisteredTestRepository`, `RegisterTestController`, `RegisterTestView`, `Bootstrap`, console integration, and passing GoogleTest/GoogleMock tests | Shared across Sprint 4 stories (`US31`, `US40`, `US50`, `US60`). |
| US30 | `Client::updatePersonalData`, `ClientMapper::toDTO`/`updateModel`, `ClientService::updatePersonalData`, `UpdateClientDataController`, `UpdateClientDataView`, console integration, and passing GoogleTest/GoogleMock tests | Integrated in `showClientMenu` alongside US31. |
| US31 | `TestSummaryDTO`, `TestResultDTO`, `RegisteredTestMapper::toSummaryDTO`/`toResultDTO`, `RegisteredTestService::getCompletedTestsByClient`/`getCompletedTestById`, `ViewTestHistoryController`, `ViewTestHistoryView`, `Bootstrap`-backed demo data in `ConsoleApp`, and 13 passing GoogleTest/GoogleMock unit and integration tests | Ready for relational database repository plugging via `RepositoryFactory`. |
| US40 | `Sample`, `RegisteredTest::recordSamples`, `BarcodeGenerator` / `SimulatedBarcodeGenerator`, `EligibleRegisteredTestDTO`, `RegisteredTestMapper::toDTO`, `RegisteredTestRepository::findEligibleTests`, `RegisteredTestService::getEligibleTests`/`recordSamples`, `RecordSamplesController`, `RecordSamplesView`, `Bootstrap::loadEmployees`, console integration, and passing GoogleTest/GoogleMock tests | Ready for external barcode API adapter substitution via `BarcodeGenerator` and relational database repository plugging via `RepositoryFactory`. |
| US50 | `ParameterResult` validation & reference-range framing, `RegisteredTest::recordParameterResults`/`hasSampleBarcode`/`isChemicalAnalysisComplete`, `TestForAnalysisDTO`, `TestParameterDTO`, `ParameterResultDTO`, `ChemicalAnalysisMapper`, `ChemicalAnalysisService`, `RegisteredTestRepository::getBySampleBarcode`, `RecordTestResultsController`, `RecordTestResultsView`, `Bootstrap::loadSampledTestsForUS50`, console integration (option 6), and 18 diverse passing GoogleTest/GoogleMock tests | Integrated end-to-end with US21, US40, US60, and US31; ready for relational database repository plugging via `RepositoryFactory`. |
| US60 | `Diagnosis`, `Report`, `ParameterResult`, `TestForDiagnosisDTO`, `ReportDTO`, `DiagnosisReportMapper`, `DiagnosisReportService`, `NotificationService`/`SimulatedNotificationService`, `CreateDiagnosisReportController`, `CreateDiagnosisReportView`, console integration, and passing tests | Supplies completed reports immediately visible in US31. |
| Cross-cutting | `App` Singleton, `config.ini` (`PERSISTENCE_MODE memory`), `RepositoryFactory` / `MemoryRepositoryFactory`, simulated role authentication in `ConsoleApp`, and 6 passing `StringUtils` tests | Relational database factory/repositories and production authentication remain future-sprint work. |

The revised diagrams express the aligned design. Differences that remain in code are recorded in Construction and Open Issues rather than represented as completed implementation work.

## 6. Integration Verification

The following end-to-end checks verify the integrated application across Sprints 3 and 4:

1. Build the current `Core`, `ConsoleApp`, and `CoreTests` targets, then run the full automated test suite (`CoreTests`). Historical pass counts must not substitute for this verification.
2. Verify startup bootstrapping (`Bootstrap::load`, `Bootstrap::loadEmployees`, `Bootstrap::loadSampledTestsForUS50`, `Bootstrap::loadAnalyzedTestsForUS60`, and `seedDemoCompletedTestsForUS31`) using `config.ini` (`PERSISTENCE_MODE memory`) through `App::getInstance()` and `RepositoryFactory`.
3. Register a new clinical analysis laboratory (`US14`) and a new client (`US20`), update that client's editable personal data (`US30`) while keeping official identifiers unchanged, and confirm that newly registered laboratories and clients are immediately available when registering a prescribed test (`US21`).
4. Record collected samples with unique automatically generated barcodes (`US40`) for an eligible test at the technician's laboratory, confirming that already sampled tests no longer appear as eligible in `US40`.
5. Locate a sampled test using any of its sample barcodes (`US50`), record validated parameter results framed within reference ranges (when numeric), and confirm that once all prescribed parameters are recorded the test becomes eligible for diagnosis (`US60`).
6. Establish a diagnosis and write a medical report (`US60`), confirming client notification dispatch and verifying that the completed test immediately appears in the authenticated Client's test history ordered descending by sample collection date (`US31`), while unreported tests remain excluded.

## 7. Artifact Maintenance

Each user-story folder contains its document, PlantUML sources under `puml/`, and matching SVG exports under `svg/`. Regenerate the SVG after a source change and verify that the exported diagram is readable and agrees with its Markdown description.

The project template directory referenced by the original skeleton is not included here. The existing US10-US13 documents provide the common structure for this package. Team task ownership remains in [TeamMembersAndTasks.md](../TeamMembersAndTasks.md); an unassigned or incomplete task must not be inferred to be completed from its presence in this index.
