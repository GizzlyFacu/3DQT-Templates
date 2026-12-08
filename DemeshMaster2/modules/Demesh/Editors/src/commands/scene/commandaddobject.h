#ifndef COMMANDADDOBJECT_H
#define COMMANDADDOBJECT_H

#include <QUndoCommand>
#include <QObject>
#include <QDebug>
#include <QUrl>
#include "selectionmanager.h"
#include "modelmanager.h"
#include "assetioservice.h"
class CommandAddObject : public QUndoCommand
{
public:
    CommandAddObject(AssetIOService* aios=nullptr,
                     QUrl fp=QUrl(),
                     ModelManager* mm = nullptr,
                     QUndoCommand* parent = nullptr)
        : QUndoCommand(parent),
        m_modelManager(mm),
        m_assetIOService(aios),
        m_filepath(fp)
    {
        // Es una buena práctica capturar el estado de la app en el constructor
        // para asegurar que guardas la foto exacta de lo que se va a aniadir.
        //setText("Eliminar elemento en posición " + QString::number(m_deletedIndex));
    }
    // undo() se llama cuando presionas Ctrl+Z
    void undo() override {
        m_modelManager->removeItem(m_modelManager->m_listModels.size()-1);
    }
    // redo() se llama al hacer push()(execute) y cuando presionas Ctrl+Y
    void redo() override {
        if (m_filepath.isEmpty()) {
            qDebug()<<"[CommandAddObject]Filepath doesn't exist";
            return;
        }
        m_assetIOService->importAsset(m_filepath);
    }
private:
    AssetIOService* m_assetIOService=nullptr;
    ModelManager* m_modelManager=nullptr;
    //saves
    QUrl m_filepath;
};

#endif // COMMANDADDOBJECT_H
