# SelectionManager
### Details


- Tracks selected Index
- This index is from **ModelManager**
- Used for panels in DemeshUI
- Where does this class is used(FOR WRITING) :*Modules/DemeshUI/editors/panels/SceneHierarchy*
- Where does this class is used(FOR READING) 
        - *Modules/DemeshUI/editors/panels/SceneHierarchy*
        - *Modules/DemeshUI/editors/panels/PanelProperties*
- In a future we can Implement a vector of selected objects.

### Registered as:
```C++
//Core
SelectionManager selManager;
qmlRegisterSingletonInstance<SelectionManager>("com.demesh.core", 1, 0, "SelectionManager", &selManager);
```
??? note "Code .h"
    ```C++ title="SelectionManager.h"
    #ifndef SELECTIONMANAGER_H
    #define SELECTIONMANAGER_H
    
    #include <QObject>
    
    class SelectionManager : public QObject
    {
        //tracks what is selected.
        Q_OBJECT
        Q_PROPERTY(int selectedIndex READ selectedIndex WRITE setSelectedIndex NOTIFY selectedIndexChanged FINAL)
    public:
        explicit SelectionManager(QObject *parent = nullptr);
    
        int selectedIndex() const;
        void setSelectedIndex(int newSelectedIndex);
    
    signals:
        void selectedIndexChanged();
    private:
        int m_selectedIndex{};
    };
    
    #endif // SELECTIONMANAGER_H
    
    
    ```
??? note "Code .cpp"
    ```C++ title="SelectionManager.cpp"
    #include "selectionmanager.h"
    #include <QDebug>
    SelectionManager::SelectionManager(QObject *parent)
        : QObject{parent}
    {}
    
    int SelectionManager::selectedIndex() const
    {
        return m_selectedIndex;
    }
    
    void SelectionManager::setSelectedIndex(int newSelectedIndex)
    {
        if (m_selectedIndex == newSelectedIndex)
            return;
        m_selectedIndex = newSelectedIndex;
        qDebug()<<"[SelectedIndex::setSelected]index: "<<m_selectedIndex;
        emit selectedIndexChanged();
    }
    ```


### Usage:

??? note "Example of usage"
    ```js title="BMenuTransform.qml"
    spinbox.onValueChanged: {
        if(SelectionManager.selectedIndex >= 0){//<------Here
            ModelManager.managerUI.updatePosition(
                        SelectionManager.selectedIndex,
                        "x",
                        location.property1.spinbox.value
            );
        }
    }
    //Also you can do "ModelManager.get(SelectionManager.selectedIndex).name" but it's a bad practice.
    ```   