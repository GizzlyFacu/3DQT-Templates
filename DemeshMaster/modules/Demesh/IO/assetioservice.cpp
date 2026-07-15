#include "assetioservice.h"
#include <filesystem>
#include <string>
AssetIOService::AssetIOService(ModelManager& manager, QObject *parent)
    : m_modelManagerInjection(manager),QObject{parent}
{}

void AssetIOService::exportAsset(const QUrl &filename, int index)
{
    //"file:///C:/Users/usuario/Documents/asd.obj" pasa a
    //"C:/Users/usuario/Documents/esotilin.obj"
    QString path = filename.toLocalFile();
    qDebug()<<path;
    ModelQT* model = m_modelManagerInjection.get(index);

    OBJImporter::exportObj(path.toStdString(),model->getMesh());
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
    m_modelManagerInjection.addModel(std::move(model1));
}
