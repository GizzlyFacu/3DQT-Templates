#ifndef COMMANDDELETEOBJECT_H
#define COMMANDDELETEOBJECT_H

#include <QUndoCommand>
#include <QObject>
#include <QDebug>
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

#endif // COMMANDDELETEOBJECT_H
