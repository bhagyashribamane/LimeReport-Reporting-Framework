cmake_minimum_required(VERSION 3.19)
project(EmployeeSystem-LimeReport LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql PrintSupport Xml Quick REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Core)
include_directories(C:/LimeReport/limereport)
link_directories(C:/LimeReport/build)

qt_standard_project_setup()

qt_add_executable(EmployeeSystem-LimeReport
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    databasemanager.h databasemanager.cpp
)

target_link_libraries(EmployeeSystem-LimeReport
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::PrintSupport
        Qt6::Qml
        Qt6::Quick
        Qt6::Sql
        limereport-qt
)
target_link_libraries(EmployeeSystem-LimeReport PRIVATE Qt6::Core)

include(GNUInstallDirs)

install(TARGETS EmployeeSystem-LimeReport
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET EmployeeSystem-LimeReport
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
