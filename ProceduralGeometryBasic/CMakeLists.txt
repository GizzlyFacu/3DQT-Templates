cmake_minimum_required(VERSION 3.16)

project(DemeshBasic VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Quick3D)
find_package(assimp REQUIRED)
qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appDemeshBasic
    src/main.cpp
)

qt_add_qml_module(appDemeshBasic
    URI DemeshBasic
    QML_FILES
        qml/Main.qml
        qml/OriginGizmo.qml
    SOURCES
        src/meshes/meshqt.h src/meshes/meshqt.cpp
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
target_include_directories(appDemeshBasic
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/meshes
)
target_link_libraries(appDemeshBasic
    PRIVATE
    Qt6::Quick
    Qt6::Quick3D
    assimp::assimp
)

install(TARGETS appDemeshBasic
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
