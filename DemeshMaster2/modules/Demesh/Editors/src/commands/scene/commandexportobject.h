#ifndef COMMANDEXPORTOBJECT_H
#define COMMANDEXPORTOBJECT_H
#include <QUndoCommand>
#include <QObject>
#include <QDebug>
#include <QUrl>

#include <memory>

#include "selectionmanager.h"
#include "modelmanager.h"
#include "assetioservice.h"

class CommandExportObject: public QUndoCommand{
public:
    CommandExportObject(AssetIOService* aios=nullptr,
                        QUrl fp=QUrl(),
                        SelectionManager* sm= nullptr,
                        ModelManager* mm = nullptr,
                        QUndoCommand* parent = nullptr)
        : QUndoCommand(parent),
        m_assetIOService(aios),
        m_filepath(fp),
        m_selectionManager(sm),
        m_modelManager(mm)
    {

        setText("Export item:");
    }
    void undo() override {
        qDebug()<<"[CommandExportObject]Undo: no hace nada";
    }
    void redo() override {
        if (m_filepath.isEmpty()) {
            qDebug()<<"[CommandExportObject]Filepath doesn't exist";
            return;
        }
        exportOBJ();
    }
    void exportOBJ(){
        ModelQT* model =m_modelManager->get(m_selectionManager->selectedIndex());
        //exports
        m_assetIOService->exportMesh(m_filepath,*model->getMeshDirty());
        //reseteamos el modelo dirty
        model->resetMeshDirty();
    }

private:
    AssetIOService* m_assetIOService=nullptr;
    SelectionManager* m_selectionManager=nullptr;
    ModelManager* m_modelManager=nullptr;
    //saves
    QUrl m_filepath;

};
#endif // COMMANDEXPORTOBJECT_H
