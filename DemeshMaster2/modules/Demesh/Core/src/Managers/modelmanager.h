#ifndef MODELMANAGER_H
#define MODELMANAGER_H

#include <QObject>
#include <QDebug>
#include <QQmlEngine>

#include <vector>
#include <memory>

#include "listmodelui.h"
#include "modelqt.h"
//ESTE ES EL NUEVO
class ModelManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(ListModelUI* managerUI READ managerUI NOTIFY managerUIChanged FINAL)

public:
    explicit ModelManager(QObject *parent = nullptr);

    std::vector<std::unique_ptr<ModelQT>> m_listModels;
    ListModelUI *managerUI() const;
    bool addModel(std::unique_ptr<ModelQT> model);
    void insertItem(const int index, std::unique_ptr<ModelQT> item);
    std::unique_ptr<ModelQT> takeItem(const int index);
    bool removeItem(const int index);
public slots:
    ModelQT* get(int index);
    //ModelQT getCopy(int index);
signals:
    void managerUIChanged();
private:
    ListModelUI *m_managerUI = nullptr;

};

#endif // MODELMANAGER_H
