#ifndef MESHQT_H
#define MESHQT_H

#include <QQuick3DGeometry>
#include <QVector3D>
#include <QList>
#include "mesh.h"
class MeshQT : public QQuick3DGeometry
{
public:
    MeshQT()=default;
    void setMesh(Mesh *mesh);
    void updateMesh(Mesh *mesh);
private:
    void rebuildGeometry();
    Mesh *model=nullptr;
    QVector3D boundsMin;
    QVector3D boundsMax;
};

#endif // MESHQT_H
