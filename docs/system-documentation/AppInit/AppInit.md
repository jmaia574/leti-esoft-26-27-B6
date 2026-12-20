# Describing App Initialization

## Overview of the Designed Approach

- The **App** class is implemented as a **Singleton** (thread-safe lazy initialization via `App::getInstance()`).
- The `getInstance()` method is _static_, meaning it is called directly on the **App** class rather than on an instance of `App` (the `:` syntax in the diagram denotes an object instance).
- Only **Controller** classes interact with `App`; the Singleton is never propagated to the Domain Layer.
- The concrete **RepositoryFactory** implementation to be instantiated is determined dynamically based on configuration settings read from `config.ini` via `ConfigFileReader`, enabling persistence strategy switching (e.g., `memory`, `MSSQLServer`, `Oracle`) at deployment time without modifying controllers, domain services, or domain entities.
- The created **RepositoryFactory** (Abstract Factory pattern) supplies repositories belonging to the same persistence family (e.g., `ClientRepository` -> `MemoryClientRepository`, `ClinicalAnalysisLaboratoryRepository` -> `MemoryClinicalAnalysisLaboratoryRepository`, `TestTypeRepository` -> `MemoryTestTypeRepository`, `RegisteredTestRepository` -> `MemoryRegisteredTestRepository`), which `App` injects into stateless domain **Service** classes (e.g., `ClientService`, `ClinicalAnalysisLaboratoryService`, `TestTypeService`, `RegisteredTestService`, `ChemicalAnalysisService`, `DiagnosisReportService`).

![AppInit](AppInit.svg)
