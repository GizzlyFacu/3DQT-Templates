#ifndef ASSETIOSERVICE_H
#define ASSETIOSERVICE_H

#include <QObject>
#include <QDebug>
#include <QString>
#include <memory>
#include "importers/objimporter.h"
#include "meshmodifier.h"

#include "modelmanager.h"//hacer de src main un module y acceder mediante target_link_libraries
class AssetIOService : public QObject
{
    Q_OBJECT
public:
    explicit AssetIOService(ModelManager& manager, QObject *parent = nullptr);
    void setMeshModifier(MeshModifier* mm){
        if(!mm){
            qDebug()<<"[AssetIOService::setMehsModifier]MeshModifier is null";
            return;
        }
        m_meshModifierInjection=mm;
    }
    void exportMesh(const QUrl &filename, Mesh& mesh);
    void exportMeshes(const QUrl& filename, Mesh& mesh, int iterationIndex);
public slots:
    void sayA(){
        qDebug()<<"asdasd";
    }
    void exportAsset(const QUrl &filename, int index);
    void importAsset(const QUrl& filename);

signals:
private:
    ModelManager& m_modelManagerInjection;
    MeshModifier* m_meshModifierInjection=nullptr;
};

#endif // ASSETIOSERVICE_H
