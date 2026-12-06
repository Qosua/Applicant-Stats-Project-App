#include "cache-manager.h"

void CacheManager::init()
{
    QObject::connect(this, &CacheManager::processTable, this, &CacheManager::processTableHandle);
}

void CacheManager::processTableHandle(const QString& tableName, const QVariantList& infoList)
{
    qDebug() << "processTable called with:" << tableName << ":" << infoList;

    QDir cacheDir(AppPathsManager::cachePath);
    QList<QString> cacheEntry = cacheDir.entryList();

    for (const QString& entry : std::as_const(cacheEntry)) {
        QList<QString> parts = entry.split('_');

        if (parts[0] != "cache" or parts[2] != tableNameInCache(tableName, infoList))
            continue;

        if (parts[1] == tableLastChangeDate(tableName)) {
            auto [faculties, applicantsList] = loadCache(tableName, infoList);
            emit sendProceededData(faculties);
            emit sendAllApplicantsData(applicantsList);
            return;
        }
    }

    auto [faculties, applicantsList] = makeCache(tableName, infoList);
    emit sendProceededData(faculties);
    emit sendAllApplicantsData(applicantsList);
}

std::pair<std::shared_ptr<QList<FacultyDirection>>, std::shared_ptr<QList<Applicant>>> CacheManager::loadCache(
    const QString& tableName, const QVariantList& infoList)
{
    emit waitForFinish();

    auto data = std::make_shared<QList<FacultyDirection>>();
    auto allList = std::make_shared<QList<Applicant>>();

    QFile file(
        AppPathsManager::cachePath + +"/cache_" + tableLastChangeDate(tableName) + "_" + tableNameInCache(tableName, infoList));

    if (!file.open(QIODevice::ReadOnly)) {
        qCritical() << file.errorString();
        return {nullptr, nullptr};
    }

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_8);

    stream >> *data;
    stream >> *allList;

    emit finished();
    return {data, allList};
}

std::pair<std::shared_ptr<QList<FacultyDirection>>, std::shared_ptr<QList<Applicant>>> CacheManager::makeCache(
    const QString& tableName, const QVariantList& infoList)
{
    emit waitForFinish();

    const QString& entryCommisionName = infoList[0].toString();
    const bool& isBachelor = infoList[1].toBool();
    const int& year = infoList[2].toInt();

    TableParserBachelor parserBachelor;
    MagicHat magicHatBachelor;

    parserBachelor.setTablePath(AppPathsManager::tablesStoragePath + "/" + tableName);
    parserBachelor.setEntryCommisionInfo(entryCommisionName, isBachelor, year);
    parserBachelor.parseTable();

    auto applicantsList = parserBachelor.getApplicants(ApplicantsFilterFlags::AdmissionsTrue, StudyType::NonBudget);
    auto allList = parserBachelor.getApplicants(ApplicantsFilterFlags::All, StudyType::NoOne);

    magicHatBachelor.setKCPFromDB(entryCommisionName, isBachelor, year);
    magicHatBachelor.setApplicantsList(std::move(applicantsList));

    magicHatBachelor.startPriorityRoundSimulation();
    magicHatBachelor.rebalanceBudgetaryPlaces();
    magicHatBachelor.startGeneralRoundSimulation();

    auto data = magicHatBachelor.faculties();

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
        AppPathsManager::cachePath + "/cache_" + tableLastChangeDate(tableName) + "_" + tableNameInCache(tableName, infoList));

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
