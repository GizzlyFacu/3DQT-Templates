#include "modelmanager.h"

ModelManager::ModelManager(QObject *parent)
    : QObject{parent}
{

    m_managerUI=new ListModelUI(this,this);
}
bool ModelManager::addModel(std::unique_ptr<ModelQT> model)
{
    if (!model)
    {
        qDebug() << "[ModelManager::addModel]Cannot add null model";
        return false;
    }
    QQmlEngine::setObjectOwnership(
        model.get(),
        QQmlEngine::CppOwnership
    );

    m_managerUI->beginInsertRowsUI(m_listModels.size());
    qDebug() << "[ModelManager::addModel]Aniadido item";
    m_listModels.push_back(std::move(model));
    m_managerUI->endInsertRowsUI();
    //mostrando paneles
    if (m_listModels.size()>0) {
        qDebug() << "[ManagerExample] Mostrando paneles:";
        m_managerUI->isEmptyChanged();
    }
    return true;
}

bool ModelManager::removeItem(const int index)
{
    if (index < 0 || static_cast<size_t>(index) >= m_listModels.size()) {
        qDebug() << "[ModelManager] Índice inválido:" << index;
        return false;
    }
    m_managerUI->beginRemoveRowsUI(index);
    m_listModels.erase(m_listModels.begin() + index);
    m_managerUI->endRemoveRowsUI();
    qDebug()<<"[ModelManager::removeItem]Item Borrado index="<<index<<" CantidadItems="<<m_listModels.size();
    //esconder paneles.
    if (m_listModels.size()<=0) {
        qDebug() << "[ManagerExample] Escondiendo paneles:";
        m_managerUI->isEmptyChanged();
    }
    return true;
}

std::unique_ptr<ModelQT> ModelManager::takeItem(const int index)
{
    if (index < 0 || static_cast<size_t>(index) >= m_listModels.size()) {
        qDebug() << "[ModelManager::takeItem] Índice inválido:" << index;
        return nullptr;
    }
    m_managerUI->beginRemoveRowsUI(index);
    std::unique_ptr<ModelQT> temp_model= std::move(m_listModels[index]);
    m_listModels.erase(m_listModels.begin() + index);
    m_managerUI->endRemoveRowsUI();
    qDebug()<<"[ModelManager::takeItem]Item quitado index="<<index<<" CantidadItems="<<m_listModels.size();
    return temp_model;
}

void ModelManager::insertItem(const int index, std::unique_ptr<ModelQT> item)
{
    if (index < 0 || index > static_cast<int>(m_listModels.size())) {
        qWarning() << "[ModelManager::insertItem] Índice inválido para insertar:" << index;
        return;
    }
    //sin esto el mesh no se muestra
    //item.get()->getGeometry()->updateFromExternal();
    // 1. Primera red de seguridad: ¿El unique_ptr tiene algo adentro?
    if (!item) {
        qDebug() << "[ModelManager::insertItem] CRASH EVITADO: El unique_ptr 'item' llegó NULO.";
        return; // Salimos para no explotar
    }

    // 1. Primera red de seguridad: ¿El unique_ptr tiene algo adentro?
    if (!item) {
        qCritical() << "[ModelManager::insertItem] CRASH EVITADO: El unique_ptr 'item' llegó NULO.";
        return; // Salimos para no explotar
    }

    // 2. Segunda red de seguridad: ¿Tiene geometría?
    auto* geometry = item->getGeometry();
    if (!geometry) {
        qWarning() << "[ModelManager::insertItem] WARNING: El ítem en el índice" << index << "no tiene Geometría (es nullptr).";
    } else {
        qDebug() << "[ModelManager::insertItem]entro a la 2da red: index"<<index;

        geometry->updateFromExternal();
    }
    m_managerUI->beginInsertRowsUI(index);
    qDebug() << "[ModelManager::insertItem]Aniadido item: index"<<index;
    // Insertamos el objeto usando std::move para que el contenedor tome el control
    m_listModels.insert(m_listModels.begin() + index, std::move(item));
    m_managerUI->endInsertRowsUI();
}

ModelQT *ModelManager::get(int index)
{
    if (index < 0 || static_cast<size_t>(index) >= m_listModels.size()) {
        qDebug() << "[ModelManager::get] Índice inválido:" << index;
        return nullptr;
    }
    return m_listModels.at(index).get();
}
/*
ModelQT ModelManager::getCopy(int index)
{
    if (index < 0 || static_cast<size_t>(index) >= m_listModels.size()) {
        qDebug() << "[ModelManager::get] Índice inválido:" << index;
        return nullptr;
    }
    return m_listModels.at(index);
}
*/

ListModelUI *ModelManager::managerUI() const
{
    return m_managerUI;
}
