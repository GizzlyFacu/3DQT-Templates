project(Core VERSION 0.1 LANGUAGES CXX)

qt_add_qml_module(${PROJECT_NAME}
    STATIC
    URI Demesh.Core
    SOURCES
        src/Model/listmodelui.h src/Model/listmodelui.cpp
        src/Mesh/mesh.h
        src/Mesh/meshqt.h src/Mesh/meshqt.cpp
        src/Managers/modelmanager.h src/Managers/modelmanager.cpp
        src/Model/modelqt.h src/Model/modelqt.cpp
        src/Mesh/meshmodifier.h src/Mesh/meshmodifier.cpp
)
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Quick
    Qt6::Quick3D
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Model
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Mesh
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Managers
)