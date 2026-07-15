project(IO VERSION 0.1 LANGUAGES CXX)

qt_add_qml_module(${PROJECT_NAME}
    STATIC
    URI Demesh.IO
    DEPENDENCIES
        TARGET Core
    SOURCES
        include/tiny_obj_loader.h
        importers/objimporter.h importers/objimporter.cpp
        assetioservice.h assetioservice.cpp
)
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Quick
    Qt6::Quick3D
    PRIVATE Core
)
target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/importers
    ${CMAKE_CURRENT_SOURCE_DIR}
)