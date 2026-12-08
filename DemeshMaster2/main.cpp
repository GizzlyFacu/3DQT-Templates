#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "apptheme.h"
#include "selectionmanager.h"
#include "modelmanager.h"
#include "editorcontroller.h"
#include "meshmodifier.h"
#include "assetioservice.h"
Mesh quadMesh;
void loadQuadMesh()
{
    //quad
    quadMesh.Vertex = {
        -0.5f,  0.5f, 0.0f, // Top left     (0)
        0.5f,  0.5f, 0.0f, // Top right    (1)
        0.5f, -0.5f, 0.0f, // Bottom right (2)
        -0.5f, -0.5f, 0.0f  // Bottom left  (3)
    };
    quadMesh.Index = {
        2, 1, 0,
        3, 2, 0
    };
}

int main(int argc, char *argv[])
{
    //cargando modelo de prueba
    loadQuadMesh();
    std::unique_ptr<Mesh> quadMeshPtr=std::make_unique<Mesh>();
    quadMeshPtr.get()->Index=quadMesh.Index;
    quadMeshPtr.get()->Vertex=quadMesh.Vertex;
    QGuiApplication app(argc, argv);

    std::unique_ptr<ModelQT> model1 = std::make_unique<ModelQT>();
    model1->setMesh(std::move(quadMeshPtr));//model2

    //Core
    ModelManager modelManager;
    modelManager.addModel(std::move(model1));
    qmlRegisterSingletonInstance<ModelManager>("com.demesh.core", 1, 0, "ModelManager", &modelManager);

    //UI
    AppTheme appTheme;
    SelectionManager selManager;
    qmlRegisterSingletonInstance<AppTheme>("com.demesh.themes", 1, 0, "Theme", &appTheme);
    qmlRegisterSingletonInstance<SelectionManager>("com.demesh.core", 1, 0, "SelectionManager", &selManager);
    //Editors: MeshModifier
    MeshModifier meshModifier;
    meshModifier.setModelManager(&modelManager);

    //AssetIO pruebas
    AssetIOService assetIO(modelManager);
    assetIO.setMeshModifier(&meshModifier);
    qmlRegisterSingletonInstance<AssetIOService>("com.demesh.io", 1, 0, "AssetIO", &assetIO);


    //Editors: EditorController
    EditorController editorController;
    editorController.setModelManager(&modelManager);
    editorController.setSelectionManager(&selManager);
    editorController.setAssetIOService(&assetIO);
    qmlRegisterSingletonInstance<EditorController>("com.demesh.editors", 1, 0, "EditorController", &editorController);
    QQmlApplicationEngine engine;
    engine.addImportPath(QString("%1/modules").arg(QGuiApplication::applicationDirPath()));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("DemeshBasic", "Main");

    return QCoreApplication::exec();
}
