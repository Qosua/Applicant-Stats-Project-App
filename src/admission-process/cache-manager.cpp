#include "cache-manager.h"

CacheManager::CacheManager(QObject* parent)
    : QObject(parent)
{}

void CacheManager::init()
{
    QObject::connect(this, &CacheManager::processTable, this, &CacheManager::processTableHandle);
}

void CacheManager::processTableHandle(const QString& tableName, const QVariantList& infoList)
{
    qDebug() << "processTable called with:" << tableName << ":" << infoList;

    emit processActiveChanged(true);
    emit progressMessageChanged(QStringLiteral("Поиск актуального кэша..."));
    emit progressChanged(0.05);

    QDir cacheDir(AppPathsManager::cachePath);
    const QList<QString> cacheEntry = cacheDir.entryList(QDir::Files);
    const QString expectedCacheName = tableNameInCache(tableName, infoList);
    const QString expectedDate = tableLastChangeDate(tableName);

    for (const QString& entry : cacheEntry) {
        const QList<QString> parts = entry.split('_');
        if (parts.size() < 3)
            continue;

        if (parts[0] != QStringLiteral("cache") or parts[2] != expectedCacheName)
            continue;

        if (parts[1] == expectedDate) {
            auto [faculties, applicantsList] = loadCache(tableName, infoList);
            emit sendProceededData(faculties);
            emit sendAllApplicantsData(applicantsList);
            emit progressChanged(1.0);
            emit progressMessageChanged(QStringLiteral("Готово"));
            emit processActiveChanged(false);
            return;
        }
    }

    auto [faculties, applicantsList] = makeCache(tableName, infoList);
    emit sendProceededData(faculties);
    emit sendAllApplicantsData(applicantsList);
    emit progressChanged(1.0);
    emit progressMessageChanged(QStringLiteral("Готово"));
    emit processActiveChanged(false);
}

std::pair<std::shared_ptr<QList<FacultyDirection>>, std::shared_ptr<QList<Applicant>>> CacheManager::loadCache(
    const QString& tableName, const QVariantList& infoList)
{
    emit waitForFinish();
    emit progressMessageChanged(QStringLiteral("Найден кэш. Чтение файла..."));
    emit progressChanged(0.35);

    auto data = std::make_shared<QList<FacultyDirection>>();
    auto allList = std::make_shared<QList<Applicant>>();

    QFile file(
        AppPathsManager::cachePath + QStringLiteral("/cache_") + tableLastChangeDate(tableName) + QStringLiteral("_")
        + tableNameInCache(tableName, infoList));

    if (!file.open(QIODevice::ReadOnly)) {
        qCritical() << file.errorString();
        emit finished();
        return {nullptr, nullptr};
    }

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_8);

    emit progressMessageChanged(QStringLiteral("Загрузка данных из кэша..."));
    emit progressChanged(0.70);

    stream >> *data;
    stream >> *allList;

    emit progressChanged(0.95);
    emit finished();
    return {data, allList};
}

std::pair<std::shared_ptr<QList<FacultyDirection>>, std::shared_ptr<QList<Applicant>>> CacheManager::makeCache(
    const QString& tableName, const QVariantList& infoList)
{
    emit waitForFinish();

    const QString entryCommisionName = infoList[0].toString();
    const bool isBachelor = infoList[1].toBool();
    const int year = infoList[2].toInt();

    emit progressMessageChanged(QStringLiteral("Чтение и парсинг таблицы..."));
    emit progressChanged(0.15);

    TableParserBachelor parserBachelor;
    MagicHat magicHatBachelor;

    parserBachelor.setTablePath(AppPathsManager::tablesStoragePath + QStringLiteral("/") + tableName);
    parserBachelor.setEntryCommisionInfo(entryCommisionName, isBachelor, year);
    parserBachelor.parseTable();

    emit progressMessageChanged(QStringLiteral("Фильтрация списков абитуриентов..."));
    emit progressChanged(0.45);

    auto applicantsList = parserBachelor.getApplicants(ApplicantsFilterFlags::AdmissionsTrue, StudyType::NonBudget);
    auto allList = parserBachelor.getApplicants(ApplicantsFilterFlags::All, StudyType::NoOne);

    emit progressMessageChanged(QStringLiteral("Загрузка КЦП из базы данных..."));
    emit progressChanged(0.55);

    magicHatBachelor.setKCPFromDB(entryCommisionName, isBachelor, year);
    magicHatBachelor.setApplicantsList(std::move(applicantsList));

    emit progressMessageChanged(QStringLiteral("Симуляция приоритетного этапа..."));
    emit progressChanged(0.65);
    magicHatBachelor.startPriorityRoundSimulation();

    emit progressMessageChanged(QStringLiteral("Ребалансировка бюджетных мест..."));
    emit progressChanged(0.75);
    magicHatBachelor.rebalanceBudgetaryPlaces();

    emit progressMessageChanged(QStringLiteral("Симуляция основного этапа..."));
    emit progressChanged(0.85);
    magicHatBachelor.startGeneralRoundSimulation();

    auto data = magicHatBachelor.faculties();

    emit progressMessageChanged(QStringLiteral("Сохранение кэша на диск..."));
    emit progressChanged(0.92);
    saveCache(data, allList, tableName, infoList);

    emit finished();
    return {data, allList};
}

void CacheManager::saveCache(
    std::shared_ptr<QList<FacultyDirection>> facultyDirection,
    std::shared_ptr<QList<Applicant>> allApplicants,
    const QString& tableName,
    const QVariantList& infoList)
{
    QFile file(
        AppPathsManager::cachePath + QStringLiteral("/cache_") + tableLastChangeDate(tableName) + QStringLiteral("_")
        + tableNameInCache(tableName, infoList));

    if (!file.open(QIODevice::WriteOnly)) {
        qCritical() << file.errorString();
        return;
    }

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_8);

    stream << *facultyDirection;
    stream << *allApplicants;

    file.close();
}

QString CacheManager::tableNameInCache(const QString& tableName, const QVariantList& infoList)
{
    QString tempName = tableName;
    tempName.replace(" ", "%");
    tempName.replace("_", "%");
    tempName += "%" + infoList.at(0).toString().replace(" ", "%").replace("_", "%");
    tempName += "%" + infoList.at(1).toString().replace(" ", "%").replace("_", "%");
    tempName += "%" + infoList.at(2).toString().replace(" ", "%").replace("_", "%");
    tempName += ".bin";
    return tempName;
}

QString CacheManager::tableLastChangeDate(const QString& tableName)
{
    QFileInfo fileInfo(AppPathsManager::tablesStoragePath + "/" + tableName);
    const QString stringDateTime = fileInfo.lastModified().toString("yyyy-MM-dd-hh-mm-ss");
    return stringDateTime;
}
