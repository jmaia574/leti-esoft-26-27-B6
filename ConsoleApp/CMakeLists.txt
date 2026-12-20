project(ConsoleApp)

add_executable(ConsoleApp
        # =====================================================
        # Main Console Application
        # =====================================================
        ConsoleApp.cpp

        # =====================================================
        # Shared View Components
        # =====================================================
        headers/views/Utils.h
        sources/views/Utils.cpp

        headers/views/BaseView.h
        sources/views/BaseView.cpp

        headers/views/BaseAuthView.h
        sources/views/BaseAuthView.cpp

        headers/views/MenuView.h
        sources/views/MenuView.cpp

        # =====================================================
        # US14 - Register Clinical Analysis Laboratory
        # =====================================================
        headers/views/RegisterClinicalAnalysisLaboratoryView.h
        sources/views/RegisterClinicalAnalysisLaboratoryView.cpp

        # =====================================================
        # US20 - Register Client
        # =====================================================
        headers/views/RegisterClientView.h
        sources/views/RegisterClientView.cpp

        # =====================================================
        # US21 - Register Test
        # =====================================================
        headers/views/RegisterTestView.h
        sources/views/RegisterTestView.cpp

        # =====================================================
        # US30 - Update Client Personal Data
        # =====================================================
        headers/views/UpdateClientDataView.h
        sources/views/UpdateClientDataView.cpp

        # =====================================================
        # US40 - Record Samples
        # =====================================================
        headers/views/RecordSamplesView.h
        sources/views/RecordSamplesView.cpp

        # =====================================================
        # US31 - View Test History and Results
        # =====================================================
        headers/views/ViewTestHistoryView.h
        sources/views/ViewTestHistoryView.cpp

        # =====================================================
        # US50 - Record Test Results
        # =====================================================
        headers/views/RecordTestResultsView.h
        sources/views/RecordTestResultsView.cpp

        # =====================================================
        # US60 - Make Diagnosis and Write Report
        # =====================================================
        headers/views/CreateDiagnosisReportView.h
        sources/views/CreateDiagnosisReportView.cpp
)

# Make ConsoleApp headers available
target_include_directories(ConsoleApp PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/headers
)

# Link ConsoleApp with Core
target_link_libraries(ConsoleApp Core)