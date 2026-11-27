project(ConsoleApp)

add_executable(ConsoleApp
        ConsoleApp.cpp
        headers/views/Utils.h
        sources/views/Utils.cpp
        headers/views/BaseView.h
        sources/views/BaseView.cpp
        headers/views/BaseAuthView.h
        sources/views/BaseAuthView.cpp
        headers/views/MenuView.h
        sources/views/MenuView.cpp
        headers/views/RegisterClientView.h
        sources/views/RegisterClientView.cpp
)

target_include_directories(ConsoleApp PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/headers
)

target_link_libraries(ConsoleApp Core)
