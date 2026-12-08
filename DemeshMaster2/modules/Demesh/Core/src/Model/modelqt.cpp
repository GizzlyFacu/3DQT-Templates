#include "modelqt.h"
#include <QQmlEngine>
ModelQT::ModelQT(QObject *parent)
    : QObject{parent}
{
    m_meshGPU= new MeshQT;
    m_meshGPU->setParent(this);
    //dandole un mesh de ejemplo
    m_meshCPU= std::make_unique<Mesh>();
    m_meshCPU.get()->Vertex = {
        -0.5f,  0.5f, 0.0f, // Top left     (0)
        0.5f,  0.5f, 0.0f, // Top right    (1)
        0.5f, -0.5f, 0.0f, // Bottom right (2)
        -0.5f, -0.5f, 0.0f  // Bottom left  (3)
    };
    m_meshCPU.get()->Index = {
        2, 1, 0,
        3, 2, 0
    };
    m_meshCPU_Dirty=std::make_unique<Mesh>();
    m_meshGPU->setMesh(m_meshCPU.get());
}

MeshQT *ModelQT::getGeometry() const
{
    return m_meshGPU;
}

QVector3D ModelQT::position() const
{
    return m_position;
}

void ModelQT::setPosition(const QVector3D &newPosition)
{
    if (m_position == newPosition)
        return;
    m_position = newPosition;
    emit positionChanged();
}

QString ModelQT::name() const
{
    return m_name;
}

void ModelQT::setName(const QString &newName)
{
    if (m_name == newName)
        return;
    m_name = newName;
    emit nameChanged();
}

