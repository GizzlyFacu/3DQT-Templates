project(Core VERSION 0.1 LANGUAGES CXX)

qt_add_qml_module(${PROJECT_NAME}
    STATIC
    URI Demesh.Core
    SOURCES
        src/listmodelui.h
        src/listmodelui.cpp
        src/mesh.h
        src/meshqt.h
        src/meshqt.cpp
        src/modelmanager.h
        src/modelmanager.cpp
        src/modelqt.h
        src/modelqt.cpp
)
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Quick
    Qt6::Quick3D

)

target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)