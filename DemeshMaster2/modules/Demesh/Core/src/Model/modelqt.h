#ifndef MODELQT_H
#define MODELQT_H

#include <QObject>
#include "meshqt.h"
#include <QDebug>
#include <QVector3D>
#include <memory>
#include <QString>
#include <QUrl>

class ModelQT : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVector3D position READ position WRITE setPosition NOTIFY positionChanged FINAL)
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged FINAL)
    Q_PROPERTY(MeshQT* getGeometry READ getGeometry CONSTANT)

public:
    explicit ModelQT(QObject *parent = nullptr);
    MeshQT *getGeometry() const;
    void setMesh(std::unique_ptr<Mesh> mesh){

        m_meshCPU=std::move(mesh);
        *m_meshCPU_Dirty=*m_meshCPU;
        m_meshGPU->setMesh(m_meshCPU.get());
    }
    void setMeshContent(Mesh &mesh){

        *m_meshCPU=mesh;
        *m_meshCPU_Dirty=*m_meshCPU;
        m_meshGPU->setMesh(m_meshCPU.get());
    }
    void setMeshDirtyContent(Mesh &mesh){
        *m_meshCPU_Dirty=mesh;
    }
    void resetMeshDirty(){
        *m_meshCPU_Dirty=*m_meshCPU;
    }
    Mesh* getMesh(){
        return m_meshCPU.get();
    }
    Mesh* getMeshDirty(){
        if (!m_meshCPU_Dirty) {
            qDebug()<<"[ModelQT::getMeshDirty]getMeshDirty is nullptr";
            return nullptr;
        }
        if(m_meshCPU_Dirty.get()->Index.size()<=0){
            qDebug()<<"[ModelQT::getMeshDirty]getMeshDirty doesn't contain anything inside uwur";
            return nullptr;
        }
        return m_meshCPU_Dirty.get();
    }
    QVector3D position() const;
    void setPosition(const QVector3D &newPosition);

    QString name() const;
    void setName(const QString &newName);

public slots:

signals:
    void positionChanged();
    void nameChanged();
private:
    std::unique_ptr<Mesh> m_meshCPU=nullptr;
    MeshQT* m_meshGPU=nullptr;
    QVector3D m_position;
    QString m_name{"Default name"};
    //Model that will be modified by modifiers
    std::unique_ptr<Mesh> m_meshCPU_Dirty=nullptr;
};

#endif // MODELQT_H
