#ifndef ASSETIOSERVICE_H
#define ASSETIOSERVICE_H

#include <QObject>
#include <QDebug>
#include <QString>
#include <memory>
#include "importers/objimporter.h"
#include "modelmanager.h"//hacer de src main un module y acceder mediante target_link_libraries

class AssetIOService : public QObject
{
    Q_OBJECT
public:
    explicit AssetIOService(ModelManager& manager, QObject *parent = nullptr);
public slots:
    void sayA(){
        qDebug()<<"asdasd";
    }
    void exportAsset(const QUrl &filename, int index);
    void importAsset(const QUrl& filename);
signals:
private:
    ModelManager& m_modelManagerInjection;
};

#endif // ASSETIOSERVICE_H
