#include "editorcontroller.h"
#include "commands/scene/commanddeleteobject.h"
#include "commands/scene/commandaddobject.h"
#include "commands/scene/commandexportobject.h"
EditorController::EditorController(QObject *parent)
    : QObject{parent}
{}

void EditorController::onDeleteObjectRequested()
{
    if (m_selectionManager->selectedIndex() == -1) {
        qDebug() << "No hay ningún objeto seleccionado para borrar.";
        return;
    }
    else if (!m_modelManager) {
        qDebug()<<"[EditorController::onDeleteObjectRequested] Whre the fuck are the managers";
        return;
    }
    auto* command = new CommandDeleteObject(m_selectionManager, m_modelManager);
    m_pilaUndo.push(command);
}

void EditorController::onAddObjectRequested(const QUrl& filepath)
{
    if (!m_assetIOService || !m_modelManager) {
        qDebug()<<"[EditorController::onAddObjectRequested] Whre the fuck are the managers";
        return;
    }
    auto* command = new CommandAddObject(m_assetIOService,filepath, m_modelManager);
    m_pilaUndo.push(command);
}

void EditorController::onExportObjectSimpleRequested(const QUrl &filepath)
{
    if (m_selectionManager->selectedIndex() == -1) {
        qDebug() << "[EditorController::onExportObjectRequested]No hay ningún objeto seleccionado para exportar.";
        return;
    }
    else if (!m_assetIOService || !m_modelManager) {
        qDebug()<<"[EditorController::onExportObjectRequested] Whre the fuck are the managers";
        return;
    }

    auto* command = new CommandExportObject(m_assetIOService,
                                            filepath,
                                            m_selectionManager,
                                            m_modelManager);
    m_pilaUndo.push(command);
}