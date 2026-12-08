#ifndef EDITORCONTROLLER_H
#define EDITORCONTROLLER_H

#include <QObject>
#include <QDebug>
#include <QUrl>
#include <QUndoCommand>
#include <QString>
#include "selectionmanager.h"
#include "modelmanager.h"
#include "assetioservice.h"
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
    void setAssetIOService(AssetIOService* aIOs){
        if (!aIOs) {
            return;
        }
        m_assetIOService=aIOs;
    }
public slots:
    void onDeleteObjectRequested();
    void onAddObjectRequested(const QUrl& filepath);
    void onExportObjectSimpleRequested(const QUrl& filepath);

    void redo(){
        if (m_pilaUndo.canRedo())m_pilaUndo.redo();
    }
    void undo(){
        if(m_pilaUndo.canUndo())m_pilaUndo.undo();
    }
private:
    SelectionManager* m_selectionManager=nullptr;
    ModelManager* m_modelManager=nullptr;
    AssetIOService* m_assetIOService=nullptr;
    QUndoStack m_pilaUndo;
};
#endif // EDITORCONTROLLER_H
