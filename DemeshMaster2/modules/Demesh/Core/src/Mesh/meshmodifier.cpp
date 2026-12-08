#include "meshmodifier.h"
#include <QDebug>
#include <QVector3D>
#include <memory>
void MeshModifier::scale(ModelQT *model, float x, float y, float z)
{
    auto mesh=std::make_unique<Mesh>(*model->getMesh());
    //modificando el tamanio por 2
    QVector3D pivot(0.0f,0.0f,0.0f);
    QVector3D scaleDif(x,y,z);
    for (size_t i = 0; i < mesh->Vertex.size(); i += 3)
    {
        QVector3D pos(
            mesh->Vertex[i + 0],
            mesh->Vertex[i + 1],
            mesh->Vertex[i + 2]
            );

        pos = pivot + (pos - pivot) * scaleDif;

        mesh->Vertex[i + 0] = pos.x();
        mesh->Vertex[i + 1] = pos.y();
        mesh->Vertex[i + 2] = pos.z();
    }
    model->setMesh(std::move(mesh));
    qDebug()<<"[MeshModifier]Se ha cambiado el tamanio de un modelo";
}

void MeshModifier::scaleFromMesh(Mesh& mesh, float x, float y, float z)
{
    QVector3D pivot(0.0f,0.0f,0.0f);
    QVector3D scaleDif(x,y,z);
    for (size_t i = 0; i < mesh.Vertex.size(); i += 3)
    {
        QVector3D pos(
            mesh.Vertex[i + 0],
            mesh.Vertex[i + 1],
            mesh.Vertex[i + 2]
            );

        pos = pivot + (pos - pivot) * scaleDif;

        mesh.Vertex[i + 0] = pos.x();
        mesh.Vertex[i + 1] = pos.y();
        mesh.Vertex[i + 2] = pos.z();
    }
    qDebug()<<"[MeshModifier]Se ha cambiado el tamanio de un mesh";
}

void MeshModifier::translateFromMesh(Mesh& mesh, float x, float y, float z)
{
    QVector3D translation(x, y, z);

    for (size_t i = 0; i < mesh.Vertex.size(); i += 3)
    {
        // Read current vertex position
        QVector3D pos(
            mesh.Vertex[i + 0],
            mesh.Vertex[i + 1],
            mesh.Vertex[i + 2]
            );

        // Apply translation
        pos += translation;

        // Write back
        mesh.Vertex[i + 0] = pos.x();
        mesh.Vertex[i + 1] = pos.y();
        mesh.Vertex[i + 2] = pos.z();
    }

    qDebug() << "[MeshModifier] Se ha trasladado un mesh";
}
/*
Mesh MeshModifier::translateToMesh(Mesh &mesh, float x, float y, float z)
{
    QVector3D translation(x, y, z);

    for (size_t i = 0; i < mesh.Vertex.size(); i += 3)
    {
        // Read current vertex position
        QVector3D pos(
            mesh.Vertex[i + 0],
            mesh.Vertex[i + 1],
            mesh.Vertex[i + 2]
            );

        // Apply translation
        pos += translation;

        // Write back
        mesh.Vertex[i + 0] = pos.x();
        mesh.Vertex[i + 1] = pos.y();
        mesh.Vertex[i + 2] = pos.z();
    }
    qDebug() << "[MeshModifier] Se ha trasladado un mesh";
    Mesh meshResult=mesh;
    return meshResult;
}
*/
Mesh MeshModifier::translateToMesh(const Mesh& mesh,float x,float y,float z)
{
    Mesh meshResult = mesh;

    QVector3D translation(x, y, z);

    for (size_t i = 0; i < meshResult.Vertex.size(); i += 3)
    {
        QVector3D pos(
            meshResult.Vertex[i],
            meshResult.Vertex[i + 1],
            meshResult.Vertex[i + 2]
            );

        pos += translation;

        meshResult.Vertex[i]     = pos.x();
        meshResult.Vertex[i + 1] = pos.y();
        meshResult.Vertex[i + 2] = pos.z();
    }

    return meshResult;
}