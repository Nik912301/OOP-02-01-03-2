cmake_minimum_required(VERSION 3.16)

project(OOP_02_01_03_2 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(appOOP_02_01_03_2
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    model.h
)

set_target_properties(appOOP_02_01_03_2 PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appOOP_02_01_03_2
    PRIVATE Qt6::Widgets
)

include(GNUInstallDirs)
install(TARGETS appOOP_02_01_03_2
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)