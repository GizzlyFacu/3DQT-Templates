# AssetIOService
### Details
*Import and Export assets*

- At the moment only supports:
- .OBJ Files using tinyobjloader
- This class is like a "container" for exporters and importers, so right now only have the .obj.
If I want a .fbx exporter importer y just need to add a new "FBXImporter" and expose its functions to this class
### Registered as:
```C++
//AssetIO 
AssetIOService assetIO(modelManager);
qmlRegisterSingletonInstance<AssetIOService>("com.demesh.io", 1, 0, "AssetIO", &assetIO);
```
??? note "Code .h"
    ```C++ title="AssetIOService.h"
    #ifndef ASSETIOSERVICE_H
    #define ASSETIOSERVICE_H
    
    #include <QObject>
    #include <QDebug>
    #include <QString>
    #include <memory>
    #include "importers/objimporter.h"
    #include "modelmanager.h"//hacer de src main un module y acceder mediante target_link_libraries
    
    class AssetIOService : public QObject
    {
        Q_OBJECT
    public:
        explicit AssetIOService(ModelManager& manager, QObject *parent = nullptr);
    public slots:
        void sayA(){
            qDebug()<<"asdasd";
        }
        void exportAsset(const QUrl &filename, int index);
        void importAsset(const QUrl& filename);
    signals:
    private:
        ModelManager& m_modelManagerInjection;
    };
    
    #endif // ASSETIOSERVICE_H
    ```
??? note "Code .cpp"
    ```C++ title="AssetIOService.cpp"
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
    
    ```


### Usage:

??? note "Example of usage"
    ```js title="BMenuTransform.qml"
    AssetIO.exportAsset(
    selectedFile,SelectionManager.selectedIndex)
    ```   