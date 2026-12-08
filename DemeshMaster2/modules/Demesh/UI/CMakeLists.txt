project(UI VERSION 0.1 LANGUAGES CXX)

qt_add_qml_module(${PROJECT_NAME}
    STATIC
    URI Demesh.UI
    QML_FILES
        Titlebar.qml
        shared/GSpinbox.qml
        shared/PropertyInput.qml
        shared/TriPropertyInputs.qml
        
        editors/panels/SceneHierarchy/SceneHierarchy.qml
        editors/panels/SceneHierarchy/delegates/SceneObjectsDelegate.qml
        editors/panels/PanelProperties/PanelProperties.qml
        editors/panels/PanelProperties/SectionTransform.qml
        editors/panels/PanelProperties/SectionExport.qml
        editors/panels/PanelProperties/BMenuTransform.qml
        editors/panels/PanelProperties/delegates/GTabButton.qml
        editors/panels/Viewport/Viewport.qml
	editors/panels/Viewport/OriginGizmo.qml

    SOURCES
        src/apptheme.h
        src/apptheme.cpp
        src/selectionmanager.h
        src/selectionmanager.cpp
    RESOURCES
        assets/arrow_foward.svg
        assets/arrow_play.svg
        assets/close.svg
        assets/cube.svg
        assets/export.svg
        assets/eye.svg
        assets/logofull.svg
        assets/logopt1.svg
        assets/logopt2.svg
        assets/maximize.svg
        assets/minus.svg
        assets/plus.svg
        assets/transform.svg
        assets/two_arrows.svg
        #fonts
        assets/Poppins/Poppins-Regular.ttf
        assets/Poppins/Poppins-SemiBold.ttf
        assets/assets.qrc

    RESOURCE_PREFIX "/"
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