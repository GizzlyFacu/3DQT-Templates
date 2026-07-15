#ifndef MODELQT_H
#define MODELQT_H

#include <QObject>
#include "meshqt.h"
#include <QDebug>
#include <QVector3D>
#include <memory>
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
        m_meshGPU->setMesh(m_meshCPU.get());
        /*
        m_meshCPU.Vertex = mesh->Vertex;
        m_meshCPU.Index = mesh->Index;
        m_meshGPU->setMesh(mesh);
        */
    }
    Mesh* getMesh(){
        return m_meshCPU.get();
    }

    QVector3D position() const;
    void setPosition(const QVector3D &newPosition);

    QString name() const;
    void setName(const QString &newName);

signals:
    void positionChanged();

    void nameChanged();

private:
    MeshQT* m_meshGPU=nullptr;
    //Mesh m_meshCPU;
    std::unique_ptr<Mesh> m_meshCPU=nullptr;
    QVector3D m_position;
    QString m_name{"Default name"};
};

#endif // MODELQT_H
