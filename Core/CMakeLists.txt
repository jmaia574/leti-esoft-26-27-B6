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
        headers/application/Bootstrap.h
        sources/application/Bootstrap.cpp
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

        # =====================================================
        # Shared TestType Domain & Persistence (Bootstrap / US21 / US31 / US60)
        # =====================================================
        headers/domain/model/TestTypeId.h
        headers/domain/model/TestTypeParameter.h
        sources/domain/model/TestTypeParameter.cpp
        headers/domain/testType/TestType.h
        sources/domain/testType/TestType.cpp
        headers/domain/repositories/TestTypeRepository.h
        headers/infrastructure/memory/MemoryTestTypeRepository.h
        sources/infrastructure/memory/MemoryTestTypeRepository.cpp
        headers/application/App.h
        sources/application/App.cpp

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
        # US21 - Register Test
        # =====================================================
        headers/domain/model/RegisteredTestId.h
        headers/domain/model/RegisteredTest.h
        sources/domain/model/RegisteredTest.cpp
        headers/domain/repositories/RegisteredTestRepository.h
        headers/infrastructure/memory/MemoryRegisteredTestRepository.h
        sources/infrastructure/memory/MemoryRegisteredTestRepository.cpp
        headers/domain/dto/TestTypeDTO.h
        headers/domain/dto/TestTypeParameterDTO.h
        headers/domain/dto/RegisteredTestDTO.h
        headers/domain/mappers/TestTypeMapper.h
        sources/domain/mappers/TestTypeMapper.cpp
        headers/domain/mappers/TestTypeParameterMapper.h
        sources/domain/mappers/TestTypeParameterMapper.cpp
        headers/domain/mappers/RegisteredTestMapper.h
        sources/domain/mappers/RegisteredTestMapper.cpp
        headers/domain/services/TestTypeService.h
        sources/domain/services/TestTypeService.cpp
        headers/domain/services/RegisteredTestService.h
        sources/domain/services/RegisteredTestService.cpp
        headers/controllers/ui/RegisterTestController.h
        sources/controllers/ui/RegisterTestController.cpp

        # =====================================================
        # US30 - Update Client Personal Data
        # =====================================================
        headers/controllers/ui/UpdateClientDataController.h
        sources/controllers/ui/UpdateClientDataController.cpp

        # =====================================================
        # US31 - View Test History and Results
        # =====================================================
        headers/domain/dto/TestSummaryDTO.h
        headers/domain/dto/TestResultDTO.h
        headers/controllers/ui/ViewTestHistoryController.h
        sources/controllers/ui/ViewTestHistoryController.cpp

        # =====================================================
        # US40 - Record Samples
        # =====================================================
        headers/domain/model/Sample.h
        sources/domain/model/Sample.cpp
        headers/domain/services/BarcodeGenerator.h
        headers/infrastructure/barcode/SimulatedBarcodeGenerator.h
        sources/infrastructure/barcode/SimulatedBarcodeGenerator.cpp
        headers/domain/dto/EligibleRegisteredTestDTO.h
        headers/controllers/ui/RecordSamplesController.h
        sources/controllers/ui/RecordSamplesController.cpp

        # =====================================================
        # US50 - Record Test Results
        # =====================================================
        headers/domain/dto/TestParameterDTO.h
        headers/domain/dto/TestForAnalysisDTO.h
        headers/domain/dto/ParameterResultDTO.h
        headers/domain/mappers/ChemicalAnalysisMapper.h
        sources/domain/mappers/ChemicalAnalysisMapper.cpp
        headers/domain/services/ChemicalAnalysisService.h
        sources/domain/services/ChemicalAnalysisService.cpp
        headers/controllers/ui/RecordTestResultsController.h
        sources/controllers/ui/RecordTestResultsController.cpp

        # =====================================================
        # US60 - Make Diagnosis and Write Report
        # =====================================================
        headers/domain/model/Diagnosis.h
        sources/domain/model/Diagnosis.cpp
        headers/domain/model/Report.h
        sources/domain/model/Report.cpp
        headers/domain/model/ParameterResult.h
        sources/domain/model/ParameterResult.cpp
        headers/domain/dto/TestForDiagnosisDTO.h
        headers/domain/dto/ReportDTO.h
        headers/domain/mappers/DiagnosisReportMapper.h
        sources/domain/mappers/DiagnosisReportMapper.cpp
        headers/domain/services/NotificationService.h
        headers/infrastructure/notification/SimulatedNotificationService.h
        sources/infrastructure/notification/SimulatedNotificationService.cpp
        headers/domain/services/DiagnosisReportService.h
        sources/domain/services/DiagnosisReportService.cpp
        headers/controllers/ui/CreateDiagnosisReportController.h
        sources/controllers/ui/CreateDiagnosisReportController.cpp
)

# Make Core headers available to this library and its consumers
target_include_directories(Core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/headers
)