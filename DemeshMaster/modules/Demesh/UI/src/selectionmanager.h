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
