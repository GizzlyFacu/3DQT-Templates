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
