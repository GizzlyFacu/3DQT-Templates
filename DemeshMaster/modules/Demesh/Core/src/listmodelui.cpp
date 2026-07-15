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
