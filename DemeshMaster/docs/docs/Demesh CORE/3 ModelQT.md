# ModelQT
### Details
*3D Model representation, also holds global world vars like position, rotation, scale, name, etc.
This class equals the [Model](https://doc.qt.io/qt-6/qml-qtquick3d-model.html) object from QML*

- Mesh CPU lives inside this class as a unique_ptr
- Mesh GPU lives inside this class as a child (qtobject) and SYNC with CPU
- ModelQT classes lives inside the ModelManager class.
??? note "Code .h"
    ```C++ title="ModelQT.h"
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
    
    
    ```
??? note "Code .cpp"
    ```C++ title="ModelQT.cpp"
    #include "modelqt.h"
    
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
    
    
    ```


### Usage:

- Shows the actual model in QML like this:
??? note "Example of usage"
    ```js title="Viewport.qml"
    Component {
        id: hitIndicator//I need to change this name later lol
        Model {
            id: root
            geometry: model.geometry//<--Global var from ModelQT Here
            position: model.position//<--Here
            scale: Qt.vector3d(100,100,100)
            materials:PrincipledMaterial {
                baseColor: Theme.highlighted
            }
        }
    }
    //model.geometry returns this class and its geometry through listmodelUI class
    ```   