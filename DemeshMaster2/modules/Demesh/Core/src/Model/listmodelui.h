#ifndef LISTMODELUI_H
#define LISTMODELUI_H

#include <QObject>
#include <QAbstractListModel>
#include <QVector3D>

#include <vector>
#include <memory>

class ModelManager;
class ListModelUI : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(bool isEmpty READ isEmpty NOTIFY isEmptyChanged FINAL)
public:
    explicit ListModelUI(QObject *parent = nullptr,ModelManager* ManagerInjection=nullptr);

    virtual int rowCount(const QModelIndex &parent) const override;
    virtual QVariant data(const QModelIndex &index, int role) const override;
    virtual QHash<int, QByteArray> roleNames() const override;

    enum Roles{
        geometryRole=Qt::UserRole+1,
        positionRole
    };
    void beginInsertRowsUI(const int index);
    void endInsertRowsUI();
    void beginRemoveRowsUI(const int index);
    void endRemoveRowsUI();
    bool isEmpty() const;

public slots:
    //void updatePosition(int row, QVector3D newPosition);
    void updatePosition(int row, const QString& axis, float value);
private:
    ModelManager* managerInjection=nullptr;
    bool m_isEmpty;

signals:

    void isEmptyChanged();
};

#endif // LISTMODELUI_H
