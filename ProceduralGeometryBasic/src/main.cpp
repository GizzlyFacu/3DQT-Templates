#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "meshqt.h"

Mesh mesh;
void modifyMesh(){
    mesh.Vertex = {
        // Triangle vertices
        0.0f,  0.5f, 0.0f, // Top
        -0.5f, -0.5f, 0.0f, // Bottom left
        0.5f, -0.5f, 0.0f  // Bottom right
    };
    mesh.Index={
        0, 1, 2
    };
}
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    modifyMesh();
    MeshQT meshqt;
    meshqt.setMesh(&mesh);
    qmlRegisterSingletonInstance<MeshQT>("com.facu", 1, 0, "MeshQT", &meshqt);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("DemeshBasic", "Main");

    return QCoreApplication::exec();
}
