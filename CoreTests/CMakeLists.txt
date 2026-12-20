project(CoreTests)

add_subdirectory(lib)

include_directories(
        ${gtest_SOURCE_DIR}/include
        ${gtest_SOURCE_DIR}
        ${gmock_SOURCE_DIR}/include
        ${gmock_SOURCE_DIR}
)

add_executable(CoreTests
        # Existing tests
        domain/shared/StringUtilsTests.cpp

        # US14 - Register Clinical Analysis Laboratory
        domain/repositories/ClinicalAnalysisLaboratoryRepositoryMock.h
        domain/model/ClinicalAnalysisLaboratoryTests.cpp
        infrastructure/memory/MemoryClinicalAnalysisLaboratoryRepositoryTests.cpp
        domain/services/ClinicalAnalysisLaboratoryServiceTests.cpp
        controllers/ui/RegisterClinicalAnalysisLaboratoryControllerTests.cpp

        # US13 - List Employees by Role
        domain/employee/EmployeeTests.cpp

        # US20 - Register Client
        domain/repositories/ClientRepositoryMock.h
        domain/services/ClientServiceMock.h
        domain/model/ClientRegistrationTests.cpp
        infrastructure/memory/MemoryClientRepositoryTests.cpp
        domain/services/RegisterClientServiceTests.cpp
        controllers/ui/RegisterClientControllerTests.cpp

        # US30 - Update Client Personal Data
        domain/model/ClientUpdateTests.cpp
        domain/services/UpdateClientDataServiceTests.cpp
        controllers/ui/UpdateClientDataControllerTests.cpp

        # US21 - Register Test
        domain/services/RegisteredTestServiceTests.cpp
        controllers/ui/RegisterTestControllerTests.cpp

        # US40 - Record Samples
        domain/model/RegisteredTestSamplesTests.cpp
        infrastructure/barcode/SimulatedBarcodeGeneratorTests.cpp
        domain/services/RecordSamplesServiceTests.cpp
        controllers/ui/RecordSamplesControllerTests.cpp

        # US50 - Record Test Results
        domain/services/ChemicalAnalysisServiceMock.h
        domain/model/ChemicalAnalysisTests.cpp
        infrastructure/memory/MemoryRegisteredTestRepositoryTests.cpp
        domain/services/ChemicalAnalysisServiceTests.cpp
        controllers/ui/RecordTestResultsControllerTests.cpp

        # US60 - Make Diagnosis and Write Report
        domain/repositories/RegisteredTestRepositoryMock.h
        domain/services/NotificationServiceMock.h
        domain/model/DiagnosisReportTests.cpp
        domain/services/DiagnosisReportServiceTests.cpp
        controllers/ui/CreateDiagnosisReportControllerTests.cpp

        # US31 - View Test History and Results
        domain/mappers/RegisteredTestMapperTests.cpp
        domain/services/ViewTestHistoryServiceTests.cpp
        controllers/ui/ViewTestHistoryControllerTests.cpp
)

target_link_libraries(CoreTests Core)
target_link_libraries(CoreTests gmock gtest gtest_main)