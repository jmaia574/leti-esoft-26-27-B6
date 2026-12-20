# Use Case Diagram (UCD)

## 1. Introduction

This document presents the Use Case Diagram of the UK Labs Management System (UKLabsMS), originally developed during Sprint 1 of the LETI-ESOFT 2026/2027 project and updated across Sprints 2, 3, and 4.

The diagram identifies the main system actors, functional requirements, and interactions derived from the UK Labs Project Assignment.

The use cases represent the system's functional scope. Sprint 2 (`US10`-`US13`), Sprint 3 (`US14`, `US20`, `US21`, `US30`), and Sprint 4 (`US31`, `US40`, `US50`, `US60`) refine selected capabilities, as mapped in Section 4. `UC` identifiers in this document and `US` identifiers in the sprint folders are separate numbering schemes.

## 2. Use Case Diagram

![UKLabsMS Use Case Diagram](svg/UCD.svg)

## 3. Actors

| Actor                           | Description |
|:--------------------------------|:---|
| Staff Member                    | Generalized actor representing operational UK Labs staff who interact with the system. |
| Administrator                   | Separate actor who manages the core information necessary for the system's operation. |
| Receptionist                    | Laboratory receptionist who registers clients and prescribed clinical tests. |
| Medical Lab Technician          | Collects biological samples and records them in the system. |
| Clinical Chemistry Technologist | Performs chemical analyses and records the obtained results. |
| Specialist Doctor               | Reviews analysis results, establishes diagnoses, and prepares diagnostic reports. |
| Client                          | Updates their own personal data and consults clinical analysis results and diagnostic reports after they become available. |
| Barcode Generation API          | External system responsible for automatically generating barcodes for collected samples. |

## 4. Business Use Cases and Sprint Story Mapping

| Use Case    | Description                           |
|:------------|:--------------------------------------|
| UC01 | Authenticate User                     |
| UC02 | Manage Clinical Analysis Laboratories |
| UC03 | Manage Employees                      |
| UC04 | Manage Test Types                     |
| UC05 | Manage Parameters                     |
| UC06 | Register Client                       |
| UC07 | Register Prescribed Test              |
| UC08 | Register Sample                       |
| UC09 | Obtain Sample Barcode                 |
| UC10 | Record Chemical Analysis Results      |
| UC11 | Prepare Diagnostic Report             |
| UC12 | View Test Results and Report          |
| UC13 | Update Personal Data                  |

The `UC` identifiers are the team's business-scope organization, not aliases for assignment user-story numbers.

### Sprint 2 Refinements

| Sprint 2 User Story | Business Use Case | Integration |
|:---|:---|:---|
| [US10 - Register a Test Type](../US10/US10.md) | UC04 - Manage Test Types | Supplies Test Type catalog entries. Linking them to Parameters through TestTypeParameter remains a separate configuration responsibility. |
| [US11 - Register a Parameter](../US11/US11.md) | UC05 - Manage Parameters | Supplies Parameter catalog entries and applicable reference values for shared use by test definitions. |
| [US12 - Register an Employee](../US12/US12.md) | UC03 - Manage Employees | Creates the Employee records that the shared repository makes available to US13. |
| [US13 - List Employees by Role](../US13/US13.md) | UC03 - Manage Employees | Reads the same Employee records without modifying them. |

### Sprint 3 Refinements

| Sprint 3 User Story | Business Use Case | Integration |
|:---|:---|:---|
| [US14 - Register a Clinical Analysis Laboratory](../US14/US14.md) | UC02 - Manage Clinical Analysis Laboratories | Registers Clinical Analysis Laboratories via the Singleton `App`, `RepositoryFactory`, `ClinicalAnalysisLaboratoryService`, and `ClinicalAnalysisLaboratoryRepository`. |
| [US20 - Register a Client](../US20/US20.md) | UC06 - Register Client | Registers Clients with unique Citizen Card, NHS, and TIF identifiers via `App`, `RepositoryFactory`, `ClientService`, `ClientMapper`, and `ClientRepository`. |
| [US21 - Register a Prescribed Test](../US21/US21.md) | UC07 - Register Prescribed Test | Depends on registered Clients (US20), Clinical Analysis Laboratories (US14), Test Types (US10), and Parameters (US11). |
| [US30 - Update Client Personal Data](../US30/US30.md) | UC13 - Update Personal Data | Reuses the `Client` entity, `ClientDTO`, `ClientMapper`, `ClientService`, and `ClientRepository` introduced in US20 to update editable personal data while keeping official identifiers read-only. |

### Sprint 4 Refinements

| Sprint 4 User Story | Business Use Case | Integration |
|:---|:---|:---|
| [US31 - View Test History and Results](../US31/US31.md) | UC12 - View Test Results and Report | Allows an authenticated Client to view an ordered list of completed tests (descending by sample collection date) and select a test to inspect its sample collection date, parameter results framed within reference values (when defined), and diagnosis report via `App`, `RepositoryFactory`, `RegisteredTestService`, `RegisteredTestRepository`, `RegisteredTestMapper`, `TestSummaryDTO`, and `TestResultDTO`. |
| [US40 - Record Samples](../US40/US40.md) | UC08 - Register Sample; UC09 - Obtain Sample Barcode | Records biological samples with automatically generated barcodes on registered tests (`US21`) at the technician's laboratory (`US14`). |
| [US50 - Record Test Results](../US50/US50.md) | UC10 - Record Chemical Analysis Results | Identifies a registered test by any of its sample barcodes (`US40`) and records validated chemical analysis `ParameterResult` values framed within reference ranges for its prescribed parameters via `App`, `RepositoryFactory`, `ChemicalAnalysisService`, `ChemicalAnalysisMapper`, and `RegisteredTestRepository`. |
| [US60 - Make Diagnosis and Write Report](../US60/US60.md) | UC11 - Prepare Diagnostic Report | Reviews recorded chemical analysis parameter results, persists `Diagnosis` and `Report` on `RegisteredTest`, notifies the `Client`, and makes results visible in `US31`. |

In particular, `UC10` is not `US10`, `UC11` is not `US11`, `UC12` is not `US12`, and `UC13` is not `US13`. The diagram notes show this refinement mapping; they do not assert additional UML include or extend relationships between the stories. [The integration overview](../README.md) records the current implementation status.

## 5. Use Case Relationships

### Actor Generalization

The Receptionist, Medical Lab Technician, Clinical Chemistry Technologist, and Specialist Doctor are specializations of the Staff Member actor. The Administrator is a separate actor, not a Staff Member, and authenticates independently.

This generalization represents their shared role as UK Labs employees while preserving their specific responsibilities.

### Include Relationship

UC08 (Register Sample) includes UC09 (Obtain Sample Barcode).

Every collected sample must be identified using a barcode automatically generated through an external API.

### Authentication

Authentication is a prerequisite for accessing the system.

The authentication mechanism may be simulated during the prototype development stage, as specified in the Project Assignment.

## 6. Business Rules

| ID | Business Rule |
|:---|:---|
| BR01 | Only a subset of UK Labs clinical analysis laboratories performs COVID-19 tests. |
| BR02 | Each registered test is associated with a client, a test type, the prescribed parameters, a prescription date, a sample collection date, and a collection laboratory. |
| BR03 | Every collected sample is associated with a registered test and identified by an automatically generated barcode. |
| BR04 | Chemical analysis results include the obtained value and the analysis date and time for each measured parameter. |
| BR05 | Clients may access their analysis results only after a specialist doctor has prepared the diagnostic report. |
| BR06 | After the specialist doctor completes the diagnosis and report, the system sends an SMS and/or email notification informing the client that the results are available. |

## 7. Modeling Decisions and Assumptions

- The use cases are organized by functional responsibility.
- The distinction between test types and registered tests is preserved.
- The Barcode Generation API is modeled as an external system because the Project Assignment explicitly requires this integration.
- Authentication is represented as a general system function rather than included in every individual use case.
- Client notification is modeled as an automatic system behavior following the completion of the diagnostic report (UC11), rather than as a separate use case.
- UC12 represents the client's ability to view test results and the diagnostic report once they become available (refined in Sprint 4 by US31).
- UC13 represents the client's ability to update their own editable personal information (refined in Sprint 3 by US30) without altering official identifiers.
- UC01 to UC13 are identifiers proposed by the team for requirements organization and traceability, distinct from the sprint user-story identifiers.

## 8. References

- LETI-ESOFT 2026/2027 - Project Assignment.
- LETI-ESOFT 2026/2027 - Project Sprint 1, Sprint 2, Sprint 3, and Sprint 4.
- [UKLabsMS Project Glossary](glossary.md).
- [Shared Domain Model](analysis.md).
- [System Documentation and Integration Overview](../README.md).
