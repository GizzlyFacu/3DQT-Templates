# EditorController
### Details
*Internally is a CommandPattern implemented with "QUndoCommand" and "QUndoStack". It's exposed to QML using a Shortcut:ctrl+z /ctrl+y.*

Commands:
- CommandDeleteObject: when u erase a model from existence.
### Registered as:
```C++
//EditorController
EditorController editorController;
editorController.setModelManager(&modelManager);
editorController.setSelectionManager(&selManager);
qmlRegisterSingletonInstance<EditorController>("com.demesh.editors", 1, 0, "EditorController", &editorController);
```
??? note "Code .h"
    ```C++ title="EditorController.h"
    #ifndef EDITORCONTROLLER_H
    #define EDITORCONTROLLER_H
    
    #include <QObject>
    #include <QDebug>
    #include <QUndoCommand>
    #include <QString>
    #include <memory>
    #include "selectionmanager.h"
    #include "modelmanager.h"
    class CommandDeleteObject: public QUndoCommand{
    public:
        CommandDeleteObject(SelectionManager* sm= nullptr, ModelManager* mm = nullptr, QUndoCommand* parent = nullptr)
            : QUndoCommand(parent),m_selectionManager(sm),m_modelManager(mm)
        {
            // setText define lo que aparecerá escrito en el QUndoView visual
            // Es una buena práctica capturar el estado de la app en el constructor
            // para asegurar que guardas la foto exacta de lo que se va a borrar.
            m_deletedIndex=m_selectionManager->selectedIndex();
            setText("Eliminar elemento en posición " + QString::number(m_deletedIndex));
        }
        // undo() se llama cuando presionas Ctrl+Z
        void undo() override {
            //agregar
            qDebug()<<"[CommandDeleteObject]Undo: se ha vuelto a poner el item";
            qDebug()<<"[CommandDeleteObject]Undo: index selected "<<m_selectionManager->selectedIndex();
            qDebug()<<"[CommandDeleteObject]Undo: index deleted"<<m_deletedIndex;
    
            // 1. Devolvemos la propiedad del objeto al modelo usando std::move
            m_modelManager->insertItem(m_deletedIndex, std::move(m_modelqt));
            // 2. Restauramos la selección para que el usuario vea qué recuperó
            m_selectionManager->setSelectedIndex(m_deletedIndex);
        }
        // redo() se llama al hacer push() y cuando presionas Ctrl+Y
        void redo() override {
            //delete object
            qDebug()<<"[CommandDeleteObject]Redo: se borra el item";
            m_modelqt=m_modelManager->takeItem(m_selectionManager->selectedIndex());
            m_selectionManager->setSelectedIndex(-1);
        }
    private:
        SelectionManager* m_selectionManager=nullptr;
        ModelManager* m_modelManager=nullptr;
        //saves
        std::unique_ptr<ModelQT> m_modelqt;
        int m_deletedIndex;
    
    };
    class EditorController : public QObject
    {
        Q_OBJECT
    public:
        explicit EditorController(QObject *parent = nullptr);
        void setSelectionManager(SelectionManager* sm){
            if (!sm) {
                return;
            }
            m_selectionManager=sm;
        }
        void setModelManager(ModelManager* mm){
            if (!mm) {
                return;
            }
            m_modelManager=mm;
        }
    public slots:
        void sayA(){qDebug()<<"olaaaaaa";}
        void onDeleteObjectRequested(){
            if (m_selectionManager->selectedIndex() == -1) {
                qDebug() << "No hay ningún objeto seleccionado para borrar.";
                return;
            }
            auto* command = new CommandDeleteObject(m_selectionManager, m_modelManager);
            m_pilaUndo.push(command);
        }
        void redo(){
            if (m_pilaUndo.canRedo())m_pilaUndo.redo();
        }
        void undo(){
            if(m_pilaUndo.canUndo())m_pilaUndo.undo();
        }
    private:
        SelectionManager* m_selectionManager=nullptr;
        ModelManager* m_modelManager=nullptr;
        QUndoStack m_pilaUndo;
    };
    #endif // EDITORCONTROLLER_H
    
    ```

### Usage:

??? note "Example of usage"
    ```js title="PanelProperties.qml"
    import com.demesh.editors
        Shortcut {
        sequences: [StandardKey.Redo]
        enabled: true
        onActivated: {
            console.log("[QML] Solicitando Redo...");
            EditorController.redo()//<----- Here
        }
    }
        
    Shortcut {
        sequences: [StandardKey.Undo]
        // El atajo solo se activa si el backend dice que hay algo que deshacer
        enabled: true
        onActivated: {
            console.log("[QML] Solicitando Undo...");
            EditorController.undo()//<----- Here
        }
    }
    
    ```   