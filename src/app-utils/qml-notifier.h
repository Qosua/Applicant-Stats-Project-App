#ifndef APPLICANTSTATSPROJECT_QMLHELPER_H
#define APPLICANTSTATSPROJECT_QMLHELPER_H

#include <QObject>
#include <QString>
#include <QVariantList>

#include "../database/database-manager.h"
#include "../windows-controlling/window-manager.h"

class QmlNotifier : public QObject
{
    Q_OBJECT
signals:
    void sendToProceedTable(const QString& tableName, const QVariantList& infoList);
    void sendNewCurrentTablePath(const QString& path);
};

#endif // APPLICANTSTATSPROJECT_QMLHELPER_H
