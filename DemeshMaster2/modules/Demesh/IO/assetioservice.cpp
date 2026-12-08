#include "assetioservice.h"
#include <QFileInfo>
#include <QDir>
#include <filesystem>
#include <string>
AssetIOService::AssetIOService(ModelManager& manager, QObject *parent)
    : m_modelManagerInjection(manager),QObject{parent}
{}

void AssetIOService::exportMesh(const QUrl &filename, Mesh &mesh)
{
    QString path = filename.toLocalFile();

    Mesh exportMesh= mesh;
    m_meshModifierInjection->scaleFromMesh(exportMesh,0.01f,0.01f,0.01f);
    OBJImporter::exportObjFromRef(path.toStdString(),exportMesh);
    qDebug()<<"[AssetIOService::exportMesh]Exportado";
}
void AssetIOService::exportMeshes(const QUrl& filename, Mesh& mesh, int iterationIndex)
{
    QFileInfo fileInfo(filename.toLocalFile());

    // Generar nuevo nombre: prueba.obj -> prueba_0.obj
    QString newFileName =
        fileInfo.completeBaseName() +
        "_" +
        QString::number(iterationIndex);

    if (!fileInfo.completeSuffix().isEmpty())
        newFileName += "." + fileInfo.completeSuffix();

    QString path = fileInfo.dir().filePath(newFileName);

    Mesh exportMesh = mesh;

    m_meshModifierInjection->scaleFromMesh(
        exportMesh, 0.01f, 0.01f, 0.01f
        );

    OBJImporter::exportObjFromRef(
        path.toStdString(),
        exportMesh
        );

    qDebug() << "[AssetIOService::exportMesh] Exportado:" << path;
}
void AssetIOService::exportAsset(const QUrl &filename, int index)
{
    //"file:///C:/Users/usuario/Documents/asd.obj" pasa a
    //"C:/Users/usuario/Documents/esotilin.obj"
    QString path = filename.toLocalFile();
    qDebug()<<path;
    ModelQT* model = m_modelManagerInjection.get(index);
    //copiamos y exportamos solo un mesh modificado
    //std::unique_ptr<Mesh> exported_model= std::make_unique<Mesh>(*model->getMesh());
    //m_meshModifierInjection->scale(exported_model.get(),0.01f,0.01f,0.01f);
    //OBJImporter::exportObj(path.toStdString(),exported_model.get());
    Mesh exportMesh= *model->getMesh();
    m_meshModifierInjection->scaleFromMesh(exportMesh,0.01f,0.01f,0.01f);
    OBJImporter::exportObjFromRef(path.toStdString(),exportMesh);
    qDebug()<<"Exportadooss";
}

void AssetIOService::importAsset(const QUrl &filename)
{
    //armar model
    QString path = filename.toLocalFile();
    qDebug()<<path;
    //sacando name
    std::filesystem::path paths = filename.toLocalFile().toStdString();
    QString modelName = QString::fromStdString(paths.stem().string());

    std::unique_ptr<ModelQT> model1 = std::make_unique<ModelQT>();
    std::unique_ptr<Mesh> meshie = std::make_unique<Mesh>();
    Mesh meshy = OBJImporter::loadFromFile(path.toStdString());
    //deberia cambiar lo que devuelve OBJImporter::loadFromFile
    meshie.get()->Index=meshy.Index;
    meshie.get()->Vertex=meshy.Vertex;
    model1->setMesh(std::move(meshie));
    model1->setName(modelName);
    m_meshModifierInjection->scale(model1.get(),100.0f,100.0f,100.0f);
    m_modelManagerInjection.addModel(std::move(model1));
}
