cmake_minimum_required(VERSION 3.16)

project(DemeshBasic VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Quick3D)
qt_standard_project_setup(REQUIRES 6.10)
# sin esto qml tira que no encuentra el "import Demesh"
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/)
set(QML_IMPORT_PATH ${QT_QML_OUTPUT_DIRECTORY}
    CACHE STRING "Import paths for Qt Creator's code model"
    FORCE
)

qt_add_executable(appDemeshBasic
    main.cpp
)
add_subdirectory(modules)
qt_add_qml_module(appDemeshBasic
    URI DemeshBasic
    DEPENDENCIES
        TARGET IO
    DEPENDENCIES
        TARGET Editors
    DEPENDENCIES
        TARGET Core
    DEPENDENCIES
        TARGET UI


    QML_FILES
    Main.qml
)
# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appDemeshBasic PROPERTIES
    #    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appDemeshBasic
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)
target_link_libraries(appDemeshBasic
    PRIVATE
    Qt6::Quick
    Qt6::Quick3D
    UI
    Editors
    Core
    IO
)

install(TARGETS appDemeshBasic
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
