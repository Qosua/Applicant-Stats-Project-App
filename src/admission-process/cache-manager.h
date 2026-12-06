#ifndef TABLEMANAGER_H
#define TABLEMANAGER_H

#include <memory>
#include <QDir>
#include <QFileSystemWatcher>
#include <QHash>
#include <QString>

#include "../app-utils/app-paths-manager.h"
#include "../applicants-faculty-priority/faculty-direction.h"
#include "../tables-processing/table-parser-bachelor.h"
#include "magic-hat.h"

class CacheManager : public QObject
{
    Q_OBJECT
public:
    void init();

    static QString tableNameInCache(const QString& tableName, const QVariantList& infoList);
    static QString tableLastChangeDate(const QString& tableName);

signals:
    void processTable(const QString& tableName, const QVariantList& infoList);
    void sendProceededData(std::shared_ptr<QList<FacultyDirection>> data);
    void sendAllApplicantsData(std::shared_ptr<QList<Applicant>> data);
    void waitForFinish();
    void finished();

private:
    void processTableHandle(const QString& tableName, const QVariantList& infoList);
    static void saveCache(
        std::shared_ptr<QList<FacultyDirection>> facultyDirection,
        std::shared_ptr<QList<Applicant>> allApplicants,
        const QString& tableName,
        const QVariantList& infoList);
#define SHPTRP(TYPE1, TYPE2) std::pair<std::shared_ptr<QList<TYPE1>>, std::shared_ptr<QList<TYPE2>>>
    SHPTRP(FacultyDirection, Applicant) loadCache(const QString& tableName, const QVariantList& infoList);
    SHPTRP(FacultyDirection, Applicant) makeCache(const QString& tableName, const QVariantList& infoList);
#undef SHPTR
};

#endif // TABLEMANAGER_H
