# MeshQT
### Details
*Mesh representation on the GPU side, consume a Mesh and sync with the CPU side.
The SYNC happens inside ModelQT class*
??? note "Code .h"
    ```C++ title="MeshQT.h"
    #ifndef MESHQT_H
    #define MESHQT_H
    
    #include <QQuick3DGeometry>
    #include <QVector3D>
    #include <QList>
    #include "mesh.h"
    class MeshQT : public QQuick3DGeometry
    {
        Q_OBJECT
    public:
        MeshQT()=default;
        void setMesh(Mesh *mesh);
        void updateFromExternal();
    private:
        void rebuildGeometry();
        Mesh *model=nullptr;
        QVector3D boundsMin;
        QVector3D boundsMax;
    };
    
    #endif // MESHQT_H
    
    ```
??? note "Code .cpp"
    ```C++ title="MeshQT.cpp"
    #include "meshqt.h"
    #include <qmath.h>
    #include <QDebug>
    
    void MeshQT::setMesh(Mesh *mesh)
    {
        qDebug()<<"[MeshQT::updateMesh]Llego una notif, actualizando mesh\n";
        model = mesh;
        clear();//importante para limbiar addAtribute.
        rebuildGeometry();
        update();
    }
    
    void MeshQT::updateFromExternal()
    {
        qDebug() << "[MeshQT] 1. Entrando a updateFromExternal";
        clear();
        qDebug() << "[MeshQT] 2. clear() superado";
        rebuildGeometry();
        qDebug() << "CRASH EN REBUILD GEOMETRY[MeshQT] 3. rebuildGeometry() superado";
        update();
        qDebug() << "[MeshQT] 4. update() superado";
    
    }
    
    void MeshQT::rebuildGeometry()
    {
        clear();
        QList<uint32_t> m_indexes;
        QList<float> m_positions;
        for (auto &x : model->Index) {
            m_indexes.append(x);
        }
        for (auto &x : model->Vertex) {
            m_positions.append(x);
        }
        //buffers que van a la gpu.
        QByteArray m_vertexBuffer;
        QByteArray m_indexBuffer;
        
        //copia de datos desde los QList a los buffers.(resize y asignacion todo junto)
        m_vertexBuffer = QByteArray(reinterpret_cast<char *>(m_positions.data()), m_positions.size() * sizeof(float));
        m_indexBuffer = QByteArray(reinterpret_cast<char *>(m_indexes.data()), m_indexes.size() * sizeof(quint32));
        
        //configuracion del vbo
        setStride(3 * sizeof(float)); //3 porque solo tenemos Position: 1 stride =(x,y,z)
        setPrimitiveType(QQuick3DGeometry::PrimitiveType::Triangles);
        addAttribute(QQuick3DGeometry::Attribute::PositionSemantic,
                     0,
                     QQuick3DGeometry::Attribute::F32Type);
        
        addAttribute(QQuick3DGeometry::Attribute::IndexSemantic, 0,
                     QQuick3DGeometry::Attribute::ComponentType::U32Type);
        //seteo
        setIndexData(m_indexBuffer);
        setVertexData(m_vertexBuffer);
        //configuracion de los bounds
        //sin esto pickable no funciona, ya que primero filtra por los bounds de los objetos.
        constexpr float maxFloat = std::numeric_limits<float>::max();
        boundsMin = QVector3D(maxFloat, maxFloat, maxFloat);
        boundsMax = QVector3D(-maxFloat, -maxFloat, -maxFloat);
        //qDebug()<<"positions: "<<m_positions.size()<<"\n";
    
        for (size_t idx = 0; idx < m_positions.size(); idx += 3) {
            float x = m_positions[idx];
            float y = m_positions[idx + 1];
            float z = m_positions[idx + 2];
    
            boundsMin.setX(std::min(boundsMin.x(), x));
            boundsMin.setY(std::min(boundsMin.y(), y));
            boundsMin.setZ(std::min(boundsMin.z(), z));
    
            boundsMax.setX(std::max(boundsMax.x(), x));
            boundsMax.setY(std::max(boundsMax.y(), y));
            boundsMax.setZ(std::max(boundsMax.z(), z));
        }
        setBounds(boundsMin, boundsMax);
        update();
    }
    
    ```


### Usage:

- Shows the actual mesh in QML like this:
??? note "Example of usage"
    ```js title="Viewport.qml"
    Component {
        id: hitIndicator
        Model {
            id: root
            geometry: model.geometry//<--Here
            position: model.position
            scale: Qt.vector3d(100,100,100)
            materials:PrincipledMaterial {
                baseColor: Theme.highlighted
            }
        }
    }
    //model.geometry returns this class through listmodelUI class
    ```   