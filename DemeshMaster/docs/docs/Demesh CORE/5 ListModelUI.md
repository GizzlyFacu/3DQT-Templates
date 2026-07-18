# ListModelUI
### Details
*QML Visual representation of the Models inside ModelManager*

- Returns global vars of Models.
- Writes global vars of Models.
- We don't want to add or delete model from this class, only vars.
- This class lives inside ModelManager: why? because a QAbstractListModel contains horrible boilerplate only for accesing variables,
so I wanted to separate responsabilities. ModelManager manage lifecyle from C++ and ListModelUI manage vars writing/reading from QML :D
### Registered as:
```C++
//Core
ModelManager modelManager;
modelManager.addModel(std::move(model1));
qmlRegisterSingletonInstance<ModelManager>("com.demesh.core", 1, 0, "ModelManager", &modelManager);
//lives inside modelManager.
```
??? note "Code .h"
    ```C++ title="ListModelUI.h"
    #ifndef LISTMODELUI_H
    #define LISTMODELUI_H
    
    #include <QObject>
    #include <QAbstractListModel>
    #include <QVector3D>
    
    #include <vector>
    #include <memory>
    
    class ModelManager;
    class ListModelUI : public QAbstractListModel
    {
        Q_OBJECT
        Q_PROPERTY(bool isEmpty READ isEmpty NOTIFY isEmptyChanged FINAL)
    public:
        explicit ListModelUI(QObject *parent = nullptr,ModelManager* ManagerInjection=nullptr);
    
        virtual int rowCount(const QModelIndex &parent) const override;
        virtual QVariant data(const QModelIndex &index, int role) const override;
        virtual QHash<int, QByteArray> roleNames() const override;
    
        enum Roles{
            geometryRole=Qt::UserRole+1,
            positionRole
        };
        void beginInsertRowsUI(const int index);
        void endInsertRowsUI();
        void beginRemoveRowsUI(const int index);
        void endRemoveRowsUI();
        bool isEmpty() const;
    
    public slots:
        //void updatePosition(int row, QVector3D newPosition);
        void updatePosition(int row, const QString& axis, float value);
    private:
        ModelManager* managerInjection=nullptr;
        bool m_isEmpty;
    
    signals:
    
        void isEmptyChanged();
    };
    
    #endif // LISTMODELUI_H
    
    ```
??? note "Code .cpp"
    ```C++ title="ListModelUI.cpp"
    #include "listmodelui.h"
    #include "modelmanager.h"
    ListModelUI::ListModelUI(QObject *parent,ModelManager* ManagerInjection)
        : QAbstractListModel{parent}
    {
        managerInjection=ManagerInjection;
    
    }
    int ListModelUI::rowCount(const QModelIndex &parent) const
    {
        Q_UNUSED(parent);
        return managerInjection->m_listModels.size();
    }
    
    QVariant ListModelUI::data(const QModelIndex &index, int role) const
    {
        if (index.isValid() && index.row()>=0 && index.row()<managerInjection->m_listModels.size()){
            ModelQT* modelResult=managerInjection->m_listModels[index.row()].get();
            switch ((Roles)role) {
            case geometryRole:
                return QVariant::fromValue(modelResult->getGeometry());
                break;
            case positionRole:
                return modelResult->position();
                break;
            }
        }
        return{};
    }
    
    QHash<int, QByteArray> ListModelUI::roleNames() const
    {
    
        QHash<int,QByteArray> result;
        result[geometryRole]="geometry";
        result[positionRole]="position";
        return result;
    }
    
    void ListModelUI::beginInsertRowsUI(const int index)
    {
        beginInsertRows(QModelIndex(),index,index);
    }
    
    void ListModelUI::endInsertRowsUI()
    {
        endInsertRows();
    }
    
    void ListModelUI::beginRemoveRowsUI(const int index)
    {
        beginRemoveRows(QModelIndex(),index,index);
    }
    
    void ListModelUI::endRemoveRowsUI()
    {
        endRemoveRows();
    }
    
    void ListModelUI::updatePosition(int row, const QString& axis, float value){
        ModelQT* model = managerInjection->m_listModels[row].get();
    
        QVector3D currentPos = model->position();
        if (axis == "x") {
            currentPos.setX(value);
        } else if (axis == "y") {
            currentPos.setY(value);
        } else if (axis == "z") {
            currentPos.setZ(value);
        } else {
            return;
        }
    
        model->setPosition(currentPos);
    
        emit dataChanged(
            index(row, 0),
            index(row, 0),
            { positionRole }
            );
    }
    
    
    
    
    bool ListModelUI::isEmpty() const
    {
        return managerInjection->m_listModels.empty();
    }
    
    ```


### Usage:

??? note "Example of usage"
    ```js title="BMenuTransform.qml"
    spinbox.onValueChanged: {
        if(SelectionManager.selectedIndex >= 0){
            ModelManager.managerUI.updatePosition(
                        SelectionManager.selectedIndex,
                        "x",
                        location.property1.spinbox.value
            );
        }
    }
    //ModelManager.managerUI.updatePosition: "managerUI" returns this class.= and ".updatePosition" a function inside this 
    ```   