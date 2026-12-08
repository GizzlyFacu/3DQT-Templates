project(Editors VERSION 0.1 LANGUAGES CXX)

qt_add_qml_module(${PROJECT_NAME}
    STATIC
    URI Demesh.Editors
    DEPENDENCIES
        TARGET UI Core
    SOURCES
        src/editorcontroller.h
        src/editorcontroller.cpp
        #scene
        src/commands/scene/commanddeleteobject.h
        src/commands/scene/commandaddobject.h
        src/commands/scene/commandexportobject.h
)
target_link_libraries(${PROJECT_NAME}
    PRIVATE Qt6::Quick Qt6::Quick3D
    PRIVATE UI Core IO
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)