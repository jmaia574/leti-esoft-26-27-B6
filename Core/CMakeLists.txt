project(Core)

add_library(Core
        # =====================================================
        # Shared Components
        # =====================================================
        headers/domain/shared/Result.h
        headers/domain/shared/StringUtils.h
        sources/domain/shared/Result.cpp
        sources/domain/shared/StringUtils.cpp

        # =====================================================
        # Sprint 3 - Base Domain Model & Persistence Architecture
        # =====================================================
        headers/application/ConfigFileReader.h
        headers/domain/model/EntityId.h
        sources/domain/model/EntityId.cpp
        headers/domain/model/Entity.h
        headers/domain/repositories/Repository.h
        headers/domain/repositories/RepositoryFactory.h
        headers/infrastructure/memory/MemoryRepository.h
        headers/infrastructure/memory/MemoryRepositoryFactory.h
        sources/infrastructure/memory/MemoryRepositoryFactory.cpp
        headers/controllers/ui/AuthController.h
        sources/controllers/ui/AuthController.cpp

        # =====================================================
        # US11 - Register Parameter
        # =====================================================
        headers/domain/parameter/Parameter.h
        sources/domain/parameter/Parameter.cpp
        headers/domain/parameter/ParameterRepository.h
        sources/domain/parameter/ParameterRepository.cpp
        headers/domain/parameter/RegisterParameter.h
        sources/domain/parameter/RegisterParameter.cpp

        # =====================================================
        # US10 - Register Test Type
        # =====================================================
        headers/domain/testType/TestType.h
        sources/domain/testType/TestType.cpp
        headers/domain/testType/TestTypeContainer.h
        sources/domain/testType/TestTypeContainer.cpp
        headers/application/App.h
        sources/application/App.cpp
        headers/application/testType/RegisterTestTypeController.h
        sources/application/testType/RegisterTestTypeController.cpp
        headers/presentation/RegisterTestTypeView.h
        sources/presentation/RegisterTestTypeView.cpp

        # =====================================================
        # US13 - List Employees by Role
        # =====================================================
        headers/domain/employee/Employee.h
        sources/domain/employee/Employee.cpp
        headers/domain/employee/EmployeeRepository.h
        sources/domain/employee/EmployeeRepository.cpp
        headers/domain/employee/ListEmployeesByRole.h
        sources/domain/employee/ListEmployeesByRole.cpp

        # =====================================================
        # US14 - Register Clinical Analysis Laboratory
        # =====================================================
        headers/domain/model/ClinicalAnalysisLaboratoryId.h
        headers/domain/model/ClinicalAnalysisLaboratory.h
        sources/domain/model/ClinicalAnalysisLaboratory.cpp
        headers/domain/dto/ClinicalAnalysisLaboratoryDTO.h
        headers/domain/mappers/ClinicalAnalysisLaboratoryMapper.h
        sources/domain/mappers/ClinicalAnalysisLaboratoryMapper.cpp
        headers/domain/repositories/ClinicalAnalysisLaboratoryRepository.h
        headers/infrastructure/memory/MemoryClinicalAnalysisLaboratoryRepository.h
        sources/infrastructure/memory/MemoryClinicalAnalysisLaboratoryRepository.cpp
        headers/domain/services/ClinicalAnalysisLaboratoryService.h
        sources/domain/services/ClinicalAnalysisLaboratoryService.cpp
        headers/controllers/ui/RegisterClinicalAnalysisLaboratoryController.h
        sources/controllers/ui/RegisterClinicalAnalysisLaboratoryController.cpp

        # =====================================================
        # US20 - Register Client
        # =====================================================
        headers/domain/model/ClientId.h
        headers/domain/model/Client.h
        sources/domain/model/Client.cpp
        headers/domain/dto/ClientDTO.h
        headers/domain/mappers/ClientMapper.h
        sources/domain/mappers/ClientMapper.cpp
        headers/domain/repositories/ClientRepository.h
        headers/infrastructure/memory/MemoryClientRepository.h
        sources/infrastructure/memory/MemoryClientRepository.cpp
        headers/domain/services/ClientService.h
        sources/domain/services/ClientService.cpp
        headers/controllers/ui/RegisterClientController.h
        sources/controllers/ui/RegisterClientController.cpp

        # =====================================================
        # US30 - Update Client Personal Data
        # =====================================================
        headers/controllers/ui/UpdateClientDataController.h
        sources/controllers/ui/UpdateClientDataController.cpp

        # =====================================================
        # US50 - Record Test Results
        # =====================================================
        headers/domain/model/RegisteredTestId.h
        headers/domain/model/Sample.h
        sources/domain/model/Sample.cpp
        headers/domain/model/ParameterResult.h
        sources/domain/model/ParameterResult.cpp
        headers/domain/model/ChemicalAnalysis.h
        sources/domain/model/ChemicalAnalysis.cpp
        headers/domain/model/RegisteredTest.h
        sources/domain/model/RegisteredTest.cpp
        headers/domain/dto/TestParameterDTO.h
        headers/domain/dto/TestForAnalysisDTO.h
        headers/domain/dto/ParameterResultDTO.h
        headers/domain/mappers/ChemicalAnalysisMapper.h
        sources/domain/mappers/ChemicalAnalysisMapper.cpp
        headers/domain/repositories/RegisteredTestRepository.h
        headers/infrastructure/memory/MemoryRegisteredTestRepository.h
        sources/infrastructure/memory/MemoryRegisteredTestRepository.cpp
        headers/domain/services/ChemicalAnalysisService.h
        sources/domain/services/ChemicalAnalysisService.cpp
        headers/controllers/ui/RecordTestResultsController.h
        sources/controllers/ui/RecordTestResultsController.cpp
)

# Make Core headers available to this library and its consumers
target_include_directories(Core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/headers
)