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

        # US11 - Register Parameter
        domain/parameter/ParameterTests.cpp

        # US10 - Register Test Type
        domain/testType/TestTypeTests.cpp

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

        # US50 - Record Test Results
        domain/repositories/RegisteredTestRepositoryMock.h
        domain/services/ChemicalAnalysisServiceMock.h
        domain/model/ChemicalAnalysisTests.cpp
        infrastructure/memory/MemoryRegisteredTestRepositoryTests.cpp
        domain/services/ChemicalAnalysisServiceTests.cpp
        controllers/ui/RecordTestResultsControllerTests.cpp
)

target_link_libraries(CoreTests Core)
target_link_libraries(CoreTests gmock gtest gtest_main)
