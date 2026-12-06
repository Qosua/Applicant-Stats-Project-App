#include "database-manager.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QStringList>

#include "../app-utils/app-paths-manager.h"

namespace {
const QString kPresetTableCol = QStringLiteral("tableName");
const QString kPresetCommisionCol = QStringLiteral("entry_commision_id");

const char* const kMappingColumns[] = {
    "unique_code",
    "score",
    "achivments_score",
    "subject_one",
    "subject_two",
    "subject_three",
    "priority_number",
    "consent",
    "competition_group",
    "phone_number",
    "email",
    "FIO",
    "BVI",
    "faculty_name",
    "isAttended",
};
constexpr int kMappingColumnsCount = 15;

/// Собирает названия текстовых колонок columns_mapping через запятую для подстановки в SQL
/// @return QString
QString mappingColumnsList()
{
    QStringList cols;
    for (const char* c : kMappingColumns)
        cols << QString::fromLatin1(c);
    return cols.join(QStringLiteral(", "));
}

/// Раскладывает поля ColumnsMapping в список значений в порядке kMappingColumns
/// @param const ColumnsMapping& m структура соответствия колонок
/// @return QStringList
QStringList toValues(const ColumnsMapping& m)
{
    return {
        m.uniqueCode,
        m.score,
        m.achivmentsScore,
        m.subjectOne,
        m.subjectTwo,
        m.subjectThree,
        m.priorityNumber,
        m.consent,
        m.competitionGroup,
        m.phoneNumber,
        m.email,
        m.fio,
        m.bvi,
        m.facultyName,
        m.isAttended};
}

/// Собирает ColumnsMapping из текущей строки запроса
/// @param const QSqlQuery& q запрос, который выбирает entry_commision_id, а затем колонки в порядке
///                          kMappingColumns
/// @return ColumnsMapping
ColumnsMapping mappingFromQuery(const QSqlQuery& q)
{
    ColumnsMapping m;
    m.entryCommisionId = q.value(0).toInt();
    m.uniqueCode = q.value(1).toString();
    m.score = q.value(2).toString();
    m.achivmentsScore = q.value(3).toString();
    m.subjectOne = q.value(4).toString();
    m.subjectTwo = q.value(5).toString();
    m.subjectThree = q.value(6).toString();
    m.priorityNumber = q.value(7).toString();
    m.consent = q.value(8).toString();
    m.competitionGroup = q.value(9).toString();
    m.phoneNumber = q.value(10).toString();
    m.email = q.value(11).toString();
    m.fio = q.value(12).toString();
    m.bvi = q.value(13).toString();
    m.facultyName = q.value(14).toString();
    m.isAttended = q.value(15).toString();
    return m;
}

/// Возвращает начало SELECT для columns_mapping (без WHERE), порядок колонок совпадает с mappingFromQuery
/// @return QString
QString mappingSelect()
{
    return QStringLiteral("SELECT entry_commision_id, ") + mappingColumnsList() + QStringLiteral(" FROM columns_mapping");
}

/// Собирает EntryCommision из текущей строки запроса
/// @param const QSqlQuery& q запрос, который выбирает id, uni_name, is_bachelor, year
/// @return EntryCommision
EntryCommision commisionFromQuery(const QSqlQuery& q)
{
    EntryCommision e;
    e.id = q.value(0).toInt();
    e.uniName = q.value(1).toString();
    e.isBachelor = q.value(2).toBool();
    e.year = q.value(3).toInt();
    return e;
}

/// Собирает KcpRecord из текущей строки запроса
/// @param const QSqlQuery& q запрос, который выбирает rowid, entry_commision_id, code, department,
///                          profile_name, study_form, study_type, kcp_count
/// @return KcpRecord
KcpRecord kcpFromQuery(const QSqlQuery& q)
{
    KcpRecord r;
    r.id = q.value(0).toInt();
    r.entryCommisionId = q.value(1).toInt();
    r.code = q.value(2).toString();
    r.department = q.value(3).toString();
    r.profileName = q.value(4).toString();
    r.studyForm = q.value(5).toInt();
    r.studyType = q.value(6).toInt();
    r.kcpCount = q.value(7).toInt();
    return r;
}

// Начало SELECT для kcp (без WHERE), порядок колонок совпадает с kcpFromQuery.
// rowid служит id записи (совпадает с id, если в таблице есть INTEGER PRIMARY KEY)
const QString kKcpSelect = QStringLiteral(
    "SELECT rowid, entry_commision_id, code, department, profile_name, study_form, study_type, kcp_count FROM kcp");

/// Привязывает поля KcpRecord (кроме id) к плейсхолдерам запроса к kcp
/// @param QSqlQuery& q подготовленный запрос с плейсхолдерами :commisionId, :code, :department, :profile,
///                     :form, :type, :count
/// @param const KcpRecord& r запись, значения которой привязываются
/// @return void
void bindKcp(QSqlQuery& q, const KcpRecord& r)
{
    q.bindValue(":commisionId", r.entryCommisionId);
    q.bindValue(":code", r.code);
    q.bindValue(":department", r.department);
    q.bindValue(":profile", r.profileName);
    q.bindValue(":form", r.studyForm);
    q.bindValue(":type", r.studyType);
    q.bindValue(":count", r.kcpCount);
}

} // namespace

DataBaseManager& DataBaseManager::instance()
{
    static DataBaseManager inst;
    return inst;
}

bool DataBaseManager::init()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(AppPathsManager::dbPath);

    if (!m_db.open()) {
        qCritical() << "SQL ERROR: cannot open database" << AppPathsManager::dbPath << m_db.lastError().text();
        return false;
    }

    QSqlQuery("PRAGMA foreign_keys = ON;", m_db);

    if (!createDatabase())
        return false;
    return fillDefaultData();
}

QSqlDatabase& DataBaseManager::db()
{
    return m_db;
}

QList<QVariantList> DataBaseManager::getEntryCommisionsList() const
{
    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return {};
    }

    QSqlQuery query(m_db);
    if (!query.exec(getQueryText("get-entry_commisions-list.sql"))) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return {};
    }

    QList<QVariantList> list;
    while (query.next()) {
        list << QVariantList{query.value("uni_name").toString(), query.value("is_bachelor").toBool(), query.value("year").toInt()};
    }

    return list;
}

int DataBaseManager::getEntryCommissionsIndexForTable(const QString& tableName) const
{
    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return -1;
    }

    QSqlQuery query(m_db);
    if (!query.prepare(getQueryText("get-table_preset_current_id.sql"))) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return -1;
    }
    query.bindValue(":tName", tableName);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return -1;
    }

    if (query.next())
        return query.value(0).toInt();

    return -1;
}

bool DataBaseManager::isTableExist(const QString& tableName) const
{
    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare(getQueryText("is-table-exist.sql"));
    query.bindValue(":tableName", tableName);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    return query.next() && query.value(0).toInt() == 1;
}

QList<QString> DataBaseManager::getEntryCommisionColumnsNamesListFromDb(const QString& name, bool isBachelor, int year) const
{
    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return {};
    }

    QSqlQuery query(m_db);
    query.prepare(getQueryText("get-columns_names.sql"));
    query.bindValue(":name", name);
    query.bindValue(":isBachelor", isBachelor);
    query.bindValue(":year", year);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return {};
    }

    QList<QString> strList;
    if (query.next())
        for (int i = 0; i < 15; ++i)
            strList.append(query.value(i).toString());

    return strList;
}

QSqlQuery* DataBaseManager::getKCP(const QString& name, const bool& isBachelor, int year) const
{
    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return nullptr;
    }

    auto* query = new QSqlQuery(m_db);
    query->prepare(getQueryText("get-kcp.sql"));
    query->bindValue(":name", name);
    query->bindValue(":isBachelor", isBachelor);
    query->bindValue(":year", year);

    if (!query->exec()) {
        qCritical() << "SQL ERROR" << query->lastError().text();
        delete query;
        return nullptr;
    }

    return query;
}

bool DataBaseManager::changeEntryCommissionsIndexForTable(const QString& tableName, int index)
{
    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare(getQueryText("change-table_preset_current_id.sql"));
    query.bindValue(":tName", tableName);
    query.bindValue(":newID", index);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    return true;
}

void DataBaseManager::addNewTablePreset(const QString& tableName, int commisionIndex)
{
    if (isTableExist(tableName)) {
        changeEntryCommissionsIndexForTable(tableName, commisionIndex);
        return;
    }

    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return;
    }

    QSqlQuery query(m_db);
    query.prepare(getQueryText("insert-current_table_preset.sql"));
    query.bindValue(":tableName", tableName);
    query.bindValue(":entry_commision_id", commisionIndex);

    if (!query.exec())
        qCritical() << "SQL ERROR" << query.lastError().text();
}

bool DataBaseManager::checkOpen() const
{
    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return false;
    }
    return true;
}

//----CRUD: entry_commisions-------------------------------------

int DataBaseManager::createEntryCommision(const EntryCommision& commision)
{
    if (!checkOpen())
        return -1;

    QSqlQuery query(m_db);
    query.prepare("INSERT INTO entry_commisions (uni_name, is_bachelor, year) VALUES (:name, :isBachelor, :year)");
    query.bindValue(":name", commision.uniName);
    query.bindValue(":isBachelor", commision.isBachelor);
    query.bindValue(":year", commision.year);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return -1;
    }

    // id вставленной записи, назначенный SQLite
    return query.lastInsertId().toInt();
}

std::optional<EntryCommision> DataBaseManager::getEntryCommision(int id) const
{
    if (!checkOpen())
        return std::nullopt;

    QSqlQuery query(m_db);
    query.prepare("SELECT id, uni_name, is_bachelor, year FROM entry_commisions WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return std::nullopt;
    }

    if (query.next())
        return commisionFromQuery(query);

    return std::nullopt;
}

QList<EntryCommision> DataBaseManager::getAllEntryCommisions() const
{
    if (!checkOpen())
        return {};

    QSqlQuery query(m_db);
    if (!query.exec("SELECT id, uni_name, is_bachelor, year FROM entry_commisions ORDER BY year, uni_name, is_bachelor")) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return {};
    }

    QList<EntryCommision> list;
    while (query.next())
        list << commisionFromQuery(query);

    return list;
}

bool DataBaseManager::updateEntryCommision(const EntryCommision& commision)
{
    if (!checkOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare("UPDATE entry_commisions SET uni_name = :name, is_bachelor = :isBachelor, year = :year WHERE id = :id");
    query.bindValue(":name", commision.uniName);
    query.bindValue(":isBachelor", commision.isBachelor);
    query.bindValue(":year", commision.year);
    query.bindValue(":id", commision.id);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    // ноль затронутых строк означает, что записи с таким ключом нет
    if (query.numRowsAffected() <= 0) {
        qWarning() << "DataBaseManager: entry commision not found, id =" << commision.id;
        return false;
    }

    return true;
}

bool DataBaseManager::deleteEntryCommision(int id)
{
    if (!checkOpen())
        return false;

    if (!m_db.transaction()) {
        qCritical() << "SQL ERROR" << "Can not start transaction:" << m_db.lastError().text();
        return false;
    }

    // сначала удаляются зависимые записи, чтобы результат не зависел от ON DELETE CASCADE в схеме,
    // и только потом сама комиссия
    const QStringList statements = {
        QStringLiteral("DELETE FROM kcp WHERE entry_commision_id = :id"),
        QStringLiteral("DELETE FROM columns_mapping WHERE entry_commision_id = :id"),
        QStringLiteral("DELETE FROM current_table_presets WHERE %1 = :id").arg(kPresetCommisionCol),
        QStringLiteral("DELETE FROM entry_commisions WHERE id = :id"),
    };

    // запросы выполняются по очереди в одной транзакции, число удалённых строк последнего запроса
    // показывает, существовала ли комиссия
    QSqlQuery query(m_db);
    int lastAffected = 0;
    for (const QString& sql : statements) {
        query.prepare(sql);
        query.bindValue(":id", id);
        if (!query.exec()) {
            qCritical() << "SQL ERROR" << query.lastError().text();
            m_db.rollback();
            return false;
        }
        lastAffected = query.numRowsAffected();
    }

    if (lastAffected <= 0) {
        qWarning() << "DataBaseManager: entry commision not found, id =" << id;
        m_db.rollback();
        return false;
    }

    if (!m_db.commit()) {
        qCritical() << "SQL ERROR" << "Can not commit transaction:" << m_db.lastError().text();
        m_db.rollback();
        return false;
    }

    return true;
}

//----CRUD: columns_mapping--------------------------------------

bool DataBaseManager::createColumnsMapping(const ColumnsMapping& mapping)
{
    if (!checkOpen())
        return false;

    // в таблице нет ограничения уникальности, поэтому дубликаты отсекаются здесь
    if (getColumnsMapping(mapping.entryCommisionId).has_value()) {
        qWarning() << "DataBaseManager: columns mapping already exists for commision" << mapping.entryCommisionId;
        return false;
    }

    // плейсхолдеры :v0...:v14 по числу текстовых колонок
    QStringList placeholders;
    for (int i = 0; i < kMappingColumnsCount; ++i)
        placeholders << QStringLiteral(":v%1").arg(i);

    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("INSERT INTO columns_mapping (entry_commision_id, %1) VALUES (:id, %2)")
                      .arg(mappingColumnsList(), placeholders.join(QStringLiteral(", "))));
    query.bindValue(":id", mapping.entryCommisionId);
    const QStringList values = toValues(mapping);
    for (int i = 0; i < kMappingColumnsCount; ++i)
        query.bindValue(QStringLiteral(":v%1").arg(i), values.at(i));

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    return true;
}

std::optional<ColumnsMapping> DataBaseManager::getColumnsMapping(int entryCommisionId) const
{
    if (!checkOpen())
        return std::nullopt;

    QSqlQuery query(m_db);
    query.prepare(mappingSelect() + QStringLiteral(" WHERE entry_commision_id = :id"));
    query.bindValue(":id", entryCommisionId);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return std::nullopt;
    }

    if (query.next())
        return mappingFromQuery(query);

    return std::nullopt;
}

QList<ColumnsMapping> DataBaseManager::getAllColumnsMappings() const
{
    if (!checkOpen())
        return {};

    QSqlQuery query(m_db);
    if (!query.exec(mappingSelect() + QStringLiteral(" ORDER BY entry_commision_id"))) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return {};
    }

    QList<ColumnsMapping> list;
    while (query.next())
        list << mappingFromQuery(query);

    return list;
}

bool DataBaseManager::updateColumnsMapping(const ColumnsMapping& mapping)
{
    if (!checkOpen())
        return false;

    // части SET вида "колонка = :vN"
    QStringList assignments;
    for (int i = 0; i < kMappingColumnsCount; ++i)
        assignments << QStringLiteral("%1 = :v%2").arg(QString::fromLatin1(kMappingColumns[i])).arg(i);

    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("UPDATE columns_mapping SET %1 WHERE entry_commision_id = :id")
                      .arg(assignments.join(QStringLiteral(", "))));
    query.bindValue(":id", mapping.entryCommisionId);
    const QStringList values = toValues(mapping);
    for (int i = 0; i < kMappingColumnsCount; ++i)
        query.bindValue(QStringLiteral(":v%1").arg(i), values.at(i));

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    // ноль затронутых строк означает, что записи с таким ключом нет
    if (query.numRowsAffected() <= 0) {
        qWarning() << "DataBaseManager: columns mapping not found for commision" << mapping.entryCommisionId;
        return false;
    }

    return true;
}

bool DataBaseManager::deleteColumnsMapping(int entryCommisionId)
{
    if (!checkOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare("DELETE FROM columns_mapping WHERE entry_commision_id = :id");
    query.bindValue(":id", entryCommisionId);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    // false, если записи с таким ключом не нашлось
    return query.numRowsAffected() > 0;
}

//----CRUD: current_table_presets--------------------------------

bool DataBaseManager::createTablePreset(const TablePreset& preset)
{
    if (!checkOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("INSERT INTO current_table_presets (%1, %2) VALUES (:name, :id)")
                      .arg(kPresetTableCol, kPresetCommisionCol));
    query.bindValue(":name", preset.tableName);
    query.bindValue(":id", preset.entryCommisionId);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    return true;
}

std::optional<TablePreset> DataBaseManager::getTablePreset(const QString& tableName) const
{
    if (!checkOpen())
        return std::nullopt;

    QSqlQuery query(m_db);
    query.prepare(
        QStringLiteral("SELECT %1, %2 FROM current_table_presets WHERE %1 = :name").arg(kPresetTableCol, kPresetCommisionCol));
    query.bindValue(":name", tableName);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return std::nullopt;
    }

    if (query.next())
        return TablePreset{query.value(0).toString(), query.value(1).toInt()};

    return std::nullopt;
}

QList<TablePreset> DataBaseManager::getAllTablePresets() const
{
    if (!checkOpen())
        return {};

    QSqlQuery query(m_db);
    if (!query.exec(
            QStringLiteral("SELECT %1, %2 FROM current_table_presets ORDER BY %1").arg(kPresetTableCol, kPresetCommisionCol))) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return {};
    }

    QList<TablePreset> list;
    while (query.next())
        list << TablePreset{query.value(0).toString(), query.value(1).toInt()};

    return list;
}

bool DataBaseManager::updateTablePreset(const TablePreset& preset)
{
    if (!checkOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare(
        QStringLiteral("UPDATE current_table_presets SET %2 = :id WHERE %1 = :name").arg(kPresetTableCol, kPresetCommisionCol));
    query.bindValue(":id", preset.entryCommisionId);
    query.bindValue(":name", preset.tableName);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    // ноль затронутых строк означает, что записи с таким ключом нет
    if (query.numRowsAffected() <= 0) {
        qWarning() << "DataBaseManager: table preset not found:" << preset.tableName;
        return false;
    }

    return true;
}

bool DataBaseManager::renameTablePreset(const QString& oldName, const QString& newName)
{
    if (!checkOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("UPDATE current_table_presets SET %1 = :newName WHERE %1 = :oldName").arg(kPresetTableCol));
    query.bindValue(":newName", newName);
    query.bindValue(":oldName", oldName);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    // ноль затронутых строк означает, что записи с таким ключом нет
    if (query.numRowsAffected() <= 0) {
        qWarning() << "DataBaseManager: table preset not found:" << oldName;
        return false;
    }

    return true;
}

bool DataBaseManager::deleteTablePreset(const QString& tableName)
{
    if (!checkOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare(QStringLiteral("DELETE FROM current_table_presets WHERE %1 = :name").arg(kPresetTableCol));
    query.bindValue(":name", tableName);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    // false, если записи с таким ключом не нашлось
    return query.numRowsAffected() > 0;
}

//----CRUD: kcp--------------------------------------------------

int DataBaseManager::createKcp(const KcpRecord& record)
{
    if (!checkOpen())
        return -1;

    QSqlQuery query(m_db);
    query.prepare(
        "INSERT INTO kcp (entry_commision_id, code, department, profile_name, study_form, study_type, kcp_count) "
        "VALUES (:commisionId, :code, :department, :profile, :form, :type, :count)");
    bindKcp(query, record);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return -1;
    }

    // id вставленной записи, назначенный SQLite
    return query.lastInsertId().toInt();
}

std::optional<KcpRecord> DataBaseManager::getKcpRecord(int id) const
{
    if (!checkOpen())
        return std::nullopt;

    QSqlQuery query(m_db);
    query.prepare(kKcpSelect + QStringLiteral(" WHERE rowid = :id"));
    query.bindValue(":id", id);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return std::nullopt;
    }

    if (query.next())
        return kcpFromQuery(query);

    return std::nullopt;
}

QList<KcpRecord> DataBaseManager::getKcpByCommision(int entryCommisionId) const
{
    if (!checkOpen())
        return {};

    QSqlQuery query(m_db);
    query.prepare(
        kKcpSelect
        + QStringLiteral(" WHERE entry_commision_id = :id ORDER BY department, code, profile_name, study_form, study_type"));
    query.bindValue(":id", entryCommisionId);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return {};
    }

    QList<KcpRecord> list;
    while (query.next())
        list << kcpFromQuery(query);

    return list;
}

QList<KcpRecord> DataBaseManager::getAllKcp() const
{
    if (!checkOpen())
        return {};

    QSqlQuery query(m_db);
    if (!query.exec(
            kKcpSelect + QStringLiteral(" ORDER BY entry_commision_id, department, code, profile_name, study_form, study_type"))) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return {};
    }

    QList<KcpRecord> list;
    while (query.next())
        list << kcpFromQuery(query);

    return list;
}

bool DataBaseManager::updateKcp(const KcpRecord& record)
{
    if (!checkOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare(
        "UPDATE kcp SET entry_commision_id = :commisionId, code = :code, department = :department, "
        "profile_name = :profile, study_form = :form, study_type = :type, kcp_count = :count "
        "WHERE rowid = :id");
    bindKcp(query, record);
    query.bindValue(":id", record.id);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    // ноль затронутых строк означает, что записи с таким ключом нет
    if (query.numRowsAffected() <= 0) {
        qWarning() << "DataBaseManager: kcp record not found, id =" << record.id;
        return false;
    }

    return true;
}

bool DataBaseManager::deleteKcp(int id)
{
    if (!checkOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare("DELETE FROM kcp WHERE rowid = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    // false, если записи с таким ключом не нашлось
    return query.numRowsAffected() > 0;
}

bool DataBaseManager::deleteKcpByCommision(int entryCommisionId)
{
    if (!checkOpen())
        return false;

    QSqlQuery query(m_db);
    query.prepare("DELETE FROM kcp WHERE entry_commision_id = :id");
    query.bindValue(":id", entryCommisionId);

    if (!query.exec()) {
        qCritical() << "SQL ERROR" << query.lastError().text();
        return false;
    }

    return true;
}

bool DataBaseManager::createDatabase()
{
    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return false;
    }

    QSqlQuery query(m_db);

    const char* tables[] = {
        "create-columns_mapping-table.sql",
        "create-current_table_presets-table.sql",
        "create-entry_commisions-table.sql",
        "create-kcp-table.sql",
    };
    for (const char* file : tables) {
        if (!query.exec(getQueryText(file))) {
            qCritical() << "SQL ERROR - DATABASE CREATION FAILED" << file << query.lastError().text();
            return false;
        }
    }

    const char* indexes[] = {
        "create-kcp-indexes.sql",
        "create-columns_mapping-indexes.sql",
    };
    for (const char* file : indexes) {
        if (!query.exec(getQueryText(file))) {
            qCritical() << "SQL ERROR - INDEXES CREATION FAILED" << file << query.lastError().text();
            return false;
        }
    }

    return true;
}

QString DataBaseManager::getQueryText(const QString& fileName)
{
    QFile file(QStringLiteral(":/src/database/sql-queries/") + fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qCritical() << "Can not open sql query file:" << fileName << file.errorString();
        return QString();
    }

    return QString::fromUtf8(file.readAll());
}

bool DataBaseManager::fillDefaultData()
{
    if (!m_db.isOpen()) {
        qCritical() << "SQL ERROR" << "DatabaseManager could not open connection to database";
        return false;
    }

    // Default data: ЯрГУ, bachelor, 2025 and 2026 (prototype taken from the reference database)
    struct KcpRow
    {
        int year;
        const char* code;
        const char* department;
        const char* profile;
        int studyForm;
        int studyType;
        int kcpCount;
    };

    static const KcpRow kKcpDefaults[] = {
        {2025, "04.03.01", "Факультет биологии и экологии", "Медицинская и фармацевтическая химия", 0, 1, 24},
        {2025, "04.03.01", "Факультет биологии и экологии", "Медицинская и фармацевтическая химия", 0, 2, 4},
        {2025, "04.03.01", "Факультет биологии и экологии", "Медицинская и фармацевтическая химия", 0, 3, 4},
        {2025, "04.03.01", "Факультет биологии и экологии", "Медицинская и фармацевтическая химия", 0, 4, 8},
        {2025, "05.03.06", "Факультет биологии и экологии", "Экологический менеджмент и аудит", 0, 1, 13},
        {2025, "05.03.06", "Факультет биологии и экологии", "Экологический менеджмент и аудит", 0, 2, 2},
        {2025, "05.03.06", "Факультет биологии и экологии", "Экологический менеджмент и аудит", 0, 3, 2},
        {2025, "05.03.06", "Факультет биологии и экологии", "Экологический менеджмент и аудит", 0, 4, 2},
        {2025, "06.03.01", "Факультет биологии и экологии", "Экспериментальная биология", 0, 1, 10},
        {2025, "06.03.01", "Факультет биологии и экологии", "Экспериментальная биология", 0, 2, 2},
        {2025, "06.03.01", "Факультет биологии и экологии", "Экспериментальная биология", 0, 3, 2},
        {2025, "06.03.01", "Факультет биологии и экологии", "Экспериментальная биология", 0, 4, 1},
        {2025, "06.03.01", "Факультет биологии и экологии", "Биоинженерия и биотехнология", 0, 1, 33},
        {2025, "06.03.01", "Факультет биологии и экологии", "Биоинженерия и биотехнология", 0, 2, 5},
        {2025, "06.03.01", "Факультет биологии и экологии", "Биоинженерия и биотехнология", 0, 3, 5},
        {2025, "06.03.01", "Факультет биологии и экологии", "Биоинженерия и биотехнология", 0, 4, 2},
        {2025,
         "01.03.02",
         "Факультет информатики и вычислительной техники",
         "Программирование и технологии искусственного интеллекта",
         0,
         1,
         45},
        {2025,
         "01.03.02",
         "Факультет информатики и вычислительной техники",
         "Программирование и технологии искусственного интеллекта",
         0,
         2,
         7},
        {2025,
         "01.03.02",
         "Факультет информатики и вычислительной техники",
         "Программирование и технологии искусственного интеллекта",
         0,
         3,
         7},
        {2025,
         "01.03.02",
         "Факультет информатики и вычислительной техники",
         "Программирование и технологии искусственного интеллекта",
         0,
         4,
         7},
        {2025, "02.03.02", "Факультет информатики и вычислительной техники", "Программирование и компьютерные науки", 0, 1, 35},
        {2025, "02.03.02", "Факультет информатики и вычислительной техники", "Программирование и компьютерные науки", 0, 2, 5},
        {2025, "02.03.02", "Факультет информатики и вычислительной техники", "Программирование и компьютерные науки", 0, 3, 5},
        {2025, "02.03.02", "Факультет информатики и вычислительной техники", "Программирование и компьютерные науки", 0, 4, 5},
        {2025,
         "09.03.03",
         "Факультет информатики и вычислительной техники",
         "Информационные технологии в цифровой экономике",
         0,
         1,
         35},
        {2025,
         "09.03.03",
         "Факультет информатики и вычислительной техники",
         "Информационные технологии в цифровой экономике",
         0,
         2,
         5},
        {2025,
         "09.03.03",
         "Факультет информатики и вычислительной техники",
         "Информационные технологии в цифровой экономике",
         0,
         3,
         5},
        {2025,
         "09.03.03",
         "Факультет информатики и вычислительной техники",
         "Информационные технологии в цифровой экономике",
         0,
         4,
         5},
        {2025, "43.03.02", "Исторический факультет", "Туризм", 0, 1, 22},
        {2025, "43.03.02", "Исторический факультет", "Туризм", 0, 2, 3},
        {2025, "43.03.02", "Исторический факультет", "Туризм", 0, 3, 3},
        {2025, "43.03.02", "Исторический факультет", "Туризм", 0, 4, 2},
        {2025, "46.03.01", "Исторический факультет", "История", 0, 1, 22},
        {2025, "46.03.01", "Исторический факультет", "История", 0, 2, 4},
        {2025, "46.03.01", "Исторический факультет", "История", 0, 3, 4},
        {2025, "46.03.01", "Исторический факультет", "История", 0, 4, 5},
        {2025, "01.03.02", "Математический факультет", "Прикладное программирование и информационные технологии", 0, 1, 46},
        {2025, "01.03.02", "Математический факультет", "Прикладное программирование и информационные технологии", 0, 2, 7},
        {2025, "01.03.02", "Математический факультет", "Прикладное программирование и информационные технологии", 0, 3, 7},
        {2025, "01.03.02", "Математический факультет", "Прикладное программирование и информационные технологии", 0, 4, 6},
        {2025, "02.03.01", "Математический факультет", "Программирование, алгоритмы и анализ данных", 0, 1, 15},
        {2025, "02.03.01", "Математический факультет", "Программирование, алгоритмы и анализ данных", 0, 2, 3},
        {2025, "02.03.01", "Математический факультет", "Программирование, алгоритмы и анализ данных", 0, 3, 3},
        {2025, "02.03.01", "Математический факультет", "Программирование, алгоритмы и анализ данных", 0, 4, 4},
        {2025, "10.03.01", "Математический факультет", "Безопасность компьютерных систем", 0, 1, 7},
        {2025, "10.03.01", "Математический факультет", "Безопасность компьютерных систем", 0, 2, 2},
        {2025, "10.03.01", "Математический факультет", "Безопасность компьютерных систем", 0, 3, 2},
        {2025, "10.03.01", "Математический факультет", "Безопасность компьютерных систем", 0, 4, 8},
        {2025, "10.05.01", "Математический факультет", "Математические методы защиты информации", 0, 1, 9},
        {2025, "10.05.01", "Математический факультет", "Математические методы защиты информации", 0, 2, 3},
        {2025, "10.05.01", "Математический факультет", "Математические методы защиты информации", 0, 3, 3},
        {2025, "10.05.01", "Математический факультет", "Математические методы защиты информации", 0, 4, 10},
        {2025, "37.03.01", "Факультет психологии", "Психология", 0, 1, 16},
        {2025, "37.03.01", "Факультет психологии", "Психология", 0, 2, 3},
        {2025, "37.03.01", "Факультет психологии", "Психология", 0, 3, 3},
        {2025, "37.03.01", "Факультет психологии", "Психология", 0, 4, 2},
        {2025, "03.00.00", "Физико-технический факультет", "Физика и Радиофизика", 0, 1, 20},
        {2025, "03.00.00", "Физико-технический факультет", "Физика и Радиофизика", 0, 2, 4},
        {2025, "03.00.00", "Физико-технический факультет", "Физика и Радиофизика", 0, 3, 4},
        {2025, "03.03.02", "Физико-технический факультет", "Физика и компьютерные технологии", 0, 4, 3},
        {2025, "03.03.03", "Физико-технический факультет", "Технологии беспроводной связи", 0, 4, 4},
        {2025, "11.00.00", "Физико-технический факультет", "Электроника, радиотехника и системы связи", 0, 1, 51},
        {2025, "11.00.00", "Физико-технический факультет", "Электроника, радиотехника и системы связи", 0, 2, 12},
        {2025, "11.00.00", "Физико-технический факультет", "Электроника, радиотехника и системы связи", 0, 3, 12},
        {2025, "11.03.01", "Физико-технический факультет", "Радиотехника", 0, 4, 10},
        {2025, "11.03.02", "Физико-технический факультет", "Инфокоммуникационные технологии и системы связи", 0, 4, 15},
        {2025,
         "11.03.04",
         "Физико-технический факультет",
         "Инновационные материалы и технологии электроники и наноэлектроники",
         0,
         4,
         12},
        {2025, "45.03.02", "Факультет иностранных языков", "Перевод и межкультурная коммуникация", 0, 1, 0},
        {2025, "45.03.02", "Факультет иностранных языков", "Перевод и межкультурная коммуникация", 0, 2, 1},
        {2025, "45.03.02", "Факультет иностранных языков", "Перевод и межкультурная коммуникация", 0, 3, 1},
        {2025, "45.03.02", "Факультет иностранных языков", "Перевод и межкультурная коммуникация", 0, 4, 1},
        {2025, "45.03.01", "Факультет иностранных языков", "Зарубежная филология (английский язык и литература)", 0, 1, 1},
        {2025, "45.03.01", "Факультет иностранных языков", "Зарубежная филология (английский язык и литература)", 0, 2, 1},
        {2025, "45.03.01", "Факультет иностранных языков", "Зарубежная филология (английский язык и литература)", 0, 3, 1},
        {2025, "45.03.01", "Факультет иностранных языков", "Зарубежная филология (английский язык и литература)", 0, 4, 0},
        {2025, "45.03.01", "Факультет филологии и коммуникации", "Прикладная филология (русский язык)", 0, 1, 2},
        {2025, "45.03.01", "Факультет филологии и коммуникации", "Прикладная филология (русский язык)", 0, 2, 1},
        {2025, "45.03.01", "Факультет филологии и коммуникации", "Прикладная филология (русский язык)", 0, 3, 1},
        {2025, "45.03.01", "Факультет филологии и коммуникации", "Прикладная филология (русский язык)", 0, 4, 1},
        {2025,
         "39.03.01",
         "Факультет социально-политических наук",
         "Организация и проведение социологических и маркетинговых исследований",
         0,
         1,
         10},
        {2025,
         "39.03.01",
         "Факультет социально-политических наук",
         "Организация и проведение социологических и маркетинговых исследований",
         0,
         2,
         2},
        {2025,
         "39.03.01",
         "Факультет социально-политических наук",
         "Организация и проведение социологических и маркетинговых исследований",
         0,
         3,
         2},
        {2025,
         "39.03.01",
         "Факультет социально-политических наук",
         "Организация и проведение социологических и маркетинговых исследований",
         0,
         4,
         1},
        {2025, "39.03.02", "Факультет социально-политических наук", "Технологии социальной работы", 0, 1, 8},
        {2025, "39.03.02", "Факультет социально-политических наук", "Технологии социальной работы", 0, 2, 2},
        {2025, "39.03.02", "Факультет социально-политических наук", "Технологии социальной работы", 0, 3, 2},
        {2025, "39.03.02", "Факультет социально-политических наук", "Технологии социальной работы", 0, 4, 2},
        {2025, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 0, 1, 8},
        {2025, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 0, 2, 2},
        {2025, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 0, 3, 2},
        {2025, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 0, 4, 2},
        {2025, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 2, 1, 9},
        {2025, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 2, 2, 2},
        {2025, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 2, 3, 2},
        {2025, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 2, 4, 2},
        {2025, "41.03.04", "Факультет социально-политических наук", "Политический менеджмент", 0, 1, 9},
        {2025, "41.03.04", "Факультет социально-политических наук", "Политический менеджмент", 0, 2, 2},
        {2025, "41.03.04", "Факультет социально-политических наук", "Политический менеджмент", 0, 3, 2},
        {2025, "41.03.04", "Факультет социально-политических наук", "Политический менеджмент", 0, 4, 2},
        {2025, "41.03.06", "Факультет социально-политических наук", "Управление публичной политикой", 0, 1, 9},
        {2025, "41.03.06", "Факультет социально-политических наук", "Управление публичной политикой", 0, 2, 2},
        {2025, "41.03.06", "Факультет социально-политических наук", "Управление публичной политикой", 0, 3, 2},
        {2025, "41.03.06", "Факультет социально-политических наук", "Управление публичной политикой", 0, 4, 1},
        {2025, "38.03.01", "Экономический факультет", "Финансовый и управленческий учет", 0, 1, 3},
        {2025, "38.03.01", "Экономический факультет", "Финансовый и управленческий учет", 0, 2, 1},
        {2025, "38.03.01", "Экономический факультет", "Финансовый и управленческий учет", 0, 3, 1},
        {2025, "38.03.01", "Экономический факультет", "Финансовый и управленческий учет", 0, 4, 2},
        {2025, "38.03.01", "Экономический факультет", "Мировая экономика и международный бизнес", 0, 1, 4},
        {2025, "38.03.01", "Экономический факультет", "Мировая экономика и международный бизнес", 0, 2, 1},
        {2025, "38.03.01", "Экономический факультет", "Мировая экономика и международный бизнес", 0, 3, 1},
        {2025, "38.03.01", "Экономический факультет", "Мировая экономика и международный бизнес", 0, 4, 1},
        {2025, "38.03.01", "Экономический факультет", "Финансы, инвестиции и банки", 0, 1, 4},
        {2025, "38.03.01", "Экономический факультет", "Финансы, инвестиции и банки", 0, 2, 1},
        {2025, "38.03.01", "Экономический факультет", "Финансы, инвестиции и банки", 0, 3, 1},
        {2025, "38.03.01", "Экономический факультет", "Финансы, инвестиции и банки", 0, 4, 0},
        {2025, "38.03.02", "Экономический факультет", "Управление проектами", 0, 1, 4},
        {2025, "38.03.02", "Экономический факультет", "Управление проектами", 0, 2, 1},
        {2025, "38.03.02", "Экономический факультет", "Управление проектами", 0, 3, 1},
        {2025, "38.03.02", "Экономический факультет", "Управление проектами", 0, 4, 1},
        {2025, "38.03.02", "Экономический факультет", "Менеджмент в инновационном и социальном предпринимательстве", 0, 1, 5},
        {2025, "38.03.02", "Экономический факультет", "Менеджмент в инновационном и социальном предпринимательстве", 0, 2, 1},
        {2025, "38.03.02", "Экономический факультет", "Менеджмент в инновационном и социальном предпринимательстве", 0, 3, 1},
        {2025, "38.03.02", "Экономический факультет", "Менеджмент в инновационном и социальном предпринимательстве", 0, 4, 0},
        {2025, "38.03.04", "Экономический факультет", "Государственные и муниципальные финансы", 0, 1, 3},
        {2025, "38.03.04", "Экономический факультет", "Государственные и муниципальные финансы", 0, 2, 1},
        {2025, "38.03.04", "Экономический факультет", "Государственные и муниципальные финансы", 0, 3, 1},
        {2025, "38.03.04", "Экономический факультет", "Государственные и муниципальные финансы", 0, 4, 1},
        {2025, "40.03.01", "Юридический факультет", "Юриспруденция", 0, 1, 14},
        {2025, "40.03.01", "Юридический факультет", "Юриспруденция", 0, 2, 3},
        {2025, "40.03.01", "Юридический факультет", "Юриспруденция", 0, 3, 3},
        {2025, "40.03.01", "Юридический факультет", "Юриспруденция", 0, 4, 3},
        {2025, "40.03.01", "Юридический факультет", "Юриспруденция", 1, 1, 10},
        {2025, "40.03.01", "Юридический факультет", "Юриспруденция", 1, 2, 2},
        {2025, "40.03.01", "Юридический факультет", "Юриспруденция", 1, 3, 2},
        {2025, "40.03.01", "Юридический факультет", "Юриспруденция", 1, 4, 3},
        {2026, "04.03.01", "Факультет биологии и экологии", "Медицинская и фармацевтическая химия", 0, 1, 32},
        {2026, "04.03.01", "Факультет биологии и экологии", "Медицинская и фармацевтическая химия", 0, 2, 4},
        {2026, "04.03.01", "Факультет биологии и экологии", "Медицинская и фармацевтическая химия", 0, 3, 4},
        {2026, "04.03.01", "Факультет биологии и экологии", "Медицинская и фармацевтическая химия", 0, 4, 0},
        {2026, "05.03.06", "Факультет биологии и экологии", "Экологический менеджмент и аудит", 0, 1, 16},
        {2026, "05.03.06", "Факультет биологии и экологии", "Экологический менеджмент и аудит", 0, 2, 2},
        {2026, "05.03.06", "Факультет биологии и экологии", "Экологический менеджмент и аудит", 0, 3, 2},
        {2026, "05.03.06", "Факультет биологии и экологии", "Экологический менеджмент и аудит", 0, 4, 0},
        {2026, "06.03.01", "Факультет биологии и экологии", "Экспериментальная биология", 0, 1, 11},
        {2026, "06.03.01", "Факультет биологии и экологии", "Экспериментальная биология", 0, 2, 2},
        {2026, "06.03.01", "Факультет биологии и экологии", "Экспериментальная биология", 0, 3, 2},
        {2026, "06.03.01", "Факультет биологии и экологии", "Экспериментальная биология", 0, 4, 0},
        {2026, "06.03.01", "Факультет биологии и экологии", "Биоинженерия и биотехнология", 0, 1, 35},
        {2026, "06.03.01", "Факультет биологии и экологии", "Биоинженерия и биотехнология", 0, 2, 5},
        {2026, "06.03.01", "Факультет биологии и экологии", "Биоинженерия и биотехнология", 0, 3, 5},
        {2026, "06.03.01", "Факультет биологии и экологии", "Биоинженерия и биотехнология", 0, 4, 0},
        {2026,
         "01.03.02",
         "Факультет информатики и вычислительной техники",
         "Программирование и технологии искусственного интеллекта",
         0,
         1,
         52},
        {2026,
         "01.03.02",
         "Факультет информатики и вычислительной техники",
         "Программирование и технологии искусственного интеллекта",
         0,
         2,
         7},
        {2026,
         "01.03.02",
         "Факультет информатики и вычислительной техники",
         "Программирование и технологии искусственного интеллекта",
         0,
         3,
         7},
        {2026,
         "01.03.02",
         "Факультет информатики и вычислительной техники",
         "Программирование и технологии искусственного интеллекта",
         0,
         4,
         0},
        {2026, "02.03.02", "Факультет информатики и вычислительной техники", "Программирование и компьютерные науки", 0, 1, 36},
        {2026, "02.03.02", "Факультет информатики и вычислительной техники", "Программирование и компьютерные науки", 0, 2, 5},
        {2026, "02.03.02", "Факультет информатики и вычислительной техники", "Программирование и компьютерные науки", 0, 3, 5},
        {2026, "02.03.02", "Факультет информатики и вычислительной техники", "Программирование и компьютерные науки", 0, 4, 1},
        {2026,
         "09.03.03",
         "Факультет информатики и вычислительной техники",
         "Информационные технологии в цифровой экономике",
         0,
         1,
         21},
        {2026,
         "09.03.03",
         "Факультет информатики и вычислительной техники",
         "Информационные технологии в цифровой экономике",
         0,
         2,
         3},
        {2026,
         "09.03.03",
         "Факультет информатики и вычислительной техники",
         "Информационные технологии в цифровой экономике",
         0,
         3,
         3},
        {2026,
         "09.03.03",
         "Факультет информатики и вычислительной техники",
         "Информационные технологии в цифровой экономике",
         0,
         4,
         0},
        {2026, "09.03.04", "Факультет информатики и вычислительной техники", "Интеллектуальная программная инженерия", 0, 1, 22},
        {2026, "09.03.04", "Факультет информатики и вычислительной техники", "Интеллектуальная программная инженерия", 0, 2, 3},
        {2026, "09.03.04", "Факультет информатики и вычислительной техники", "Интеллектуальная программная инженерия", 0, 3, 3},
        {2026, "09.03.04", "Факультет информатики и вычислительной техники", "Интеллектуальная программная инженерия", 0, 4, 0},
        {2026, "43.03.02", "Исторический факультет", "Туризм", 0, 1, 20},
        {2026, "43.03.02", "Исторический факультет", "Туризм", 0, 2, 3},
        {2026, "43.03.02", "Исторический факультет", "Туризм", 0, 3, 3},
        {2026, "43.03.02", "Исторический факультет", "Туризм", 0, 4, 0},
        {2026, "46.03.01", "Исторический факультет", "История", 0, 1, 24},
        {2026, "46.03.01", "Исторический факультет", "История", 0, 2, 4},
        {2026, "46.03.01", "Исторический факультет", "История", 0, 3, 5},
        {2026, "46.03.01", "Исторический факультет", "История", 0, 4, 0},
        {2026, "01.03.02", "Математический факультет", "ПМИ+: науки о данных", 0, 1, 15},
        {2026, "01.03.02", "Математический факультет", "ПМИ+: науки о данных", 0, 2, 2},
        {2026, "01.03.02", "Математический факультет", "ПМИ+: науки о данных", 0, 3, 2},
        {2026, "01.03.02", "Математический факультет", "ПМИ+: науки о данных", 0, 4, 1},
        {2026, "01.03.02", "Математический факультет", "Прикладное программирование и информационные технологии", 0, 1, 35},
        {2026, "01.03.02", "Математический факультет", "Прикладное программирование и информационные технологии", 0, 2, 5},
        {2026, "01.03.02", "Математический факультет", "Прикладное программирование и информационные технологии", 0, 3, 5},
        {2026, "01.03.02", "Математический факультет", "Прикладное программирование и информационные технологии", 0, 4, 0},
        {2026, "02.03.01", "Математический факультет", "Машинное обучение и основы программной инженерии", 0, 1, 19},
        {2026, "02.03.01", "Математический факультет", "Машинное обучение и основы программной инженерии", 0, 2, 3},
        {2026, "02.03.01", "Математический факультет", "Машинное обучение и основы программной инженерии", 0, 3, 3},
        {2026, "02.03.01", "Математический факультет", "Машинное обучение и основы программной инженерии", 0, 4, 0},
        {2026, "10.03.01", "Математический факультет", "Безопасность компьютерных систем", 0, 1, 16},
        {2026, "10.03.01", "Математический факультет", "Безопасность компьютерных систем", 0, 2, 2},
        {2026, "10.03.01", "Математический факультет", "Безопасность компьютерных систем", 0, 3, 2},
        {2026, "10.03.01", "Математический факультет", "Безопасность компьютерных систем", 0, 4, 0},
        {2026, "10.05.01", "Математический факультет", "Математические методы защиты информации", 0, 1, 19},
        {2026, "10.05.01", "Математический факультет", "Математические методы защиты информации", 0, 2, 3},
        {2026, "10.05.01", "Математический факультет", "Математические методы защиты информации", 0, 3, 3},
        {2026, "10.05.01", "Математический факультет", "Математические методы защиты информации", 0, 4, 0},
        {2026, "37.03.01", "Факультет психологии", "Психология", 0, 1, 17},
        {2026, "37.03.01", "Факультет психологии", "Психология", 0, 2, 3},
        {2026, "37.03.01", "Факультет психологии", "Психология", 0, 3, 3},
        {2026, "37.03.01", "Факультет психологии", "Психология", 0, 4, 0},
        {2026, "03.00.00", "Физико-технический факультет", "Физика и Радиофизика", 0, 1, 25},
        {2026, "03.00.00", "Физико-технический факультет", "Физика и Радиофизика", 0, 2, 4},
        {2026, "03.00.00", "Физико-технический факультет", "Физика и Радиофизика", 0, 3, 4},
        {2026, "03.03.02", "Физико-технический факультет", "Физика и компьютерные технологии", 0, 4, 2},
        {2026, "11.00.00", "Физико-технический факультет", "Электроника, радиотехника и системы связи", 0, 1, 17},
        {2026, "11.00.00", "Физико-технический факультет", "Электроника, радиотехника и системы связи", 0, 2, 3},
        {2026, "11.00.00", "Физико-технический факультет", "Электроника, радиотехника и системы связи", 0, 3, 3},
        {2026, "11.03.01", "Физико-технический факультет", "Радиотехника", 0, 4, 2},
        {2026, "11.03.02", "Физико-технический факультет", "Инфокоммуникационные технологии и системы связи", 0, 1, 76},
        {2026, "11.03.02", "Физико-технический факультет", "Инфокоммуникационные технологии и системы связи", 0, 2, 10},
        {2026, "11.03.02", "Физико-технический факультет", "Инфокоммуникационные технологии и системы связи", 0, 3, 10},
        {2026, "11.03.04", "Физико-технический факультет", "Микроэлектроника и наноэлектроника", 0, 4, 2},
        {2026,
         "45.03.01",
         "Факультет филологии, иностранных языков и межкультурной коммуникации",
         "Прикладная филология и искусственный интеллект",
         0,
         1,
         2},
        {2026,
         "45.03.01",
         "Факультет филологии, иностранных языков и межкультурной коммуникации",
         "Прикладная филология и искусственный интеллект",
         0,
         2,
         1},
        {2026,
         "45.03.01",
         "Факультет филологии, иностранных языков и межкультурной коммуникации",
         "Прикладная филология и искусственный интеллект",
         0,
         3,
         1},
        {2026,
         "45.03.01",
         "Факультет филологии, иностранных языков и межкультурной коммуникации",
         "Прикладная филология и искусственный интеллект",
         0,
         4,
         0},
        {2026,
         "45.03.02",
         "Факультет филологии, иностранных языков и межкультурной коммуникации",
         "Перевод и межкультурная коммуникация",
         0,
         1,
         3},
        {2026,
         "45.03.02",
         "Факультет филологии, иностранных языков и межкультурной коммуникации",
         "Перевод и межкультурная коммуникация",
         0,
         2,
         1},
        {2026,
         "45.03.02",
         "Факультет филологии, иностранных языков и межкультурной коммуникации",
         "Перевод и межкультурная коммуникация",
         0,
         3,
         1},
        {2026,
         "45.03.02",
         "Факультет филологии, иностранных языков и межкультурной коммуникации",
         "Перевод и межкультурная коммуникация",
         0,
         4,
         0},
        {2026, "39.03.01", "Факультет социально-политических наук", "Социальная аналитика и маркетинговые исследования", 0, 1, 8},
        {2026, "39.03.01", "Факультет социально-политических наук", "Социальная аналитика и маркетинговые исследования", 0, 2, 2},
        {2026, "39.03.01", "Факультет социально-политических наук", "Социальная аналитика и маркетинговые исследования", 0, 3, 2},
        {2026, "39.03.01", "Факультет социально-политических наук", "Социальная аналитика и маркетинговые исследования", 0, 4, 0},
        {2026, "39.03.02", "Факультет социально-политических наук", "Технологии социальной работы", 0, 1, 11},
        {2026, "39.03.02", "Факультет социально-политических наук", "Технологии социальной работы", 0, 2, 2},
        {2026, "39.03.02", "Факультет социально-политических наук", "Технологии социальной работы", 0, 3, 2},
        {2026, "39.03.02", "Факультет социально-политических наук", "Технологии социальной работы", 0, 4, 0},
        {2026, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 0, 1, 7},
        {2026, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 0, 2, 2},
        {2026, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 0, 3, 2},
        {2026, "39.03.03", "Факультет социально-политических наук", "Управление молодежными проектами", 0, 4, 1},
        {2026, "41.03.04", "Факультет социально-политических наук", "Политический менеджмент", 0, 1, 7},
        {2026, "41.03.04", "Факультет социально-политических наук", "Политический менеджмент", 0, 2, 2},
        {2026, "41.03.04", "Факультет социально-политических наук", "Политический менеджмент", 0, 3, 2},
        {2026, "41.03.04", "Факультет социально-политических наук", "Политический менеджмент", 0, 4, 0},
        {2026, "41.03.06", "Факультет социально-политических наук", "Управление публичной политикой", 0, 1, 12},
        {2026, "41.03.06", "Факультет социально-политических наук", "Управление публичной политикой", 0, 2, 2},
        {2026, "41.03.06", "Факультет социально-политических наук", "Управление публичной политикой", 0, 3, 2},
        {2026, "41.03.06", "Факультет социально-политических наук", "Управление публичной политикой", 0, 4, 0},
        {2026, "38.03.01", "Экономический факультет", "Финансовый и управленческий учет", 0, 1, 0},
        {2026, "38.03.01", "Экономический факультет", "Финансовый и управленческий учет", 0, 2, 1},
        {2026, "38.03.01", "Экономический факультет", "Финансовый и управленческий учет", 0, 3, 1},
        {2026, "38.03.01", "Экономический факультет", "Финансовый и управленческий учет", 0, 4, 2},
        {2026, "38.03.01", "Экономический факультет", "Мировая экономика и международный бизнес", 0, 1, 1},
        {2026, "38.03.01", "Экономический факультет", "Мировая экономика и международный бизнес", 0, 2, 1},
        {2026, "38.03.01", "Экономический факультет", "Мировая экономика и международный бизнес", 0, 3, 1},
        {2026, "38.03.01", "Экономический факультет", "Мировая экономика и международный бизнес", 0, 4, 1},
        {2026, "38.03.01", "Экономический факультет", "Финансы, инвестиции и банки", 0, 1, 1},
        {2026, "38.03.01", "Экономический факультет", "Финансы, инвестиции и банки", 0, 2, 1},
        {2026, "38.03.01", "Экономический факультет", "Финансы, инвестиции и банки", 0, 3, 1},
        {2026, "38.03.01", "Экономический факультет", "Финансы, инвестиции и банки", 0, 4, 0},
        {2026, "38.03.02", "Экономический факультет", "Управление проектами", 0, 1, 1},
        {2026, "38.03.02", "Экономический факультет", "Управление проектами", 0, 2, 1},
        {2026, "38.03.02", "Экономический факультет", "Управление проектами", 0, 3, 1},
        {2026, "38.03.02", "Экономический факультет", "Управление проектами", 0, 4, 0},
        {2026, "38.03.02", "Экономический факультет", "Менеджмент в инновационном и социальном предпринимательстве", 0, 1, 0},
        {2026, "38.03.02", "Экономический факультет", "Менеджмент в инновационном и социальном предпринимательстве", 0, 2, 1},
        {2026, "38.03.02", "Экономический факультет", "Менеджмент в инновационном и социальном предпринимательстве", 0, 3, 1},
        {2026, "38.03.02", "Экономический факультет", "Менеджмент в инновационном и социальном предпринимательстве", 0, 4, 0},
        {2026, "38.03.04", "Экономический факультет", "Государственное и муниципальное управление", 0, 1, 4},
        {2026, "38.03.04", "Экономический факультет", "Государственное и муниципальное управление", 0, 2, 1},
        {2026, "38.03.04", "Экономический факультет", "Государственное и муниципальное управление", 0, 3, 1},
        {2026, "38.03.04", "Экономический факультет", "Государственное и муниципальное управление", 0, 4, 0},
        {2026, "40.03.01", "Юридический факультет", "Юриспруденция", 0, 1, 16},
        {2026, "40.03.01", "Юридический факультет", "Юриспруденция", 0, 2, 3},
        {2026, "40.03.01", "Юридический факультет", "Юриспруденция", 0, 3, 3},
        {2026, "40.03.01", "Юридический факультет", "Юриспруденция", 0, 4, 3},
        {2026, "40.03.01", "Юридический факультет", "Юриспруденция", 1, 1, 13},
        {2026, "40.03.01", "Юридический факультет", "Юриспруденция", 1, 2, 2},
        {2026, "40.03.01", "Юридический факультет", "Юриспруденция", 1, 3, 2},
        {2026, "40.03.01", "Юридический факультет", "Юриспруденция", 1, 4, 0},
    };

    // 2025 и 2026
    static const char* kColumnsDefaults[] = {
        "Уникальный код",                        // unique_code
        "Сумма баллов",                          // score
        "Сумма баллов за инд.дост.(конкурсные)", // achivments_score
        "Предмет1",                              // subject_one
        "Предмет2",                              // subject_two
        "Предмет3",                              // subject_three
        "Приоритет",                             // priority_number
        "Согласие на зачисление",                // consent
        "Конкурсная группа",                     // competition_group
        "Телефон",                               // phone_number
        "E-mail",                                // email
        "ФИО",                                   // FIO
        "Без вступительных испытаний",           // BVI
        "Подразделение",                         // faculty_name
        "Участвует в конкурсе",                  // isAttended
    };

    static const int kYears[] = {2025, 2026};

    static const char* kUniName = "ЯрГУ";

    if (!m_db.transaction()) {
        qCritical() << "SQL ERROR" << "Can not start transaction:" << m_db.lastError().text();
        return false;
    }

    auto fail = [this](const QSqlQuery& q) {
        qCritical() << "SQL ERROR - DEFAULT DATA FILL FAILED" << q.lastError().text();
        m_db.rollback();
        return false;
    };

    QSqlQuery query(m_db);

    for (int year : kYears) {
        // 1. Entry commission
        query.prepare("INSERT OR IGNORE INTO entry_commisions (uni_name, is_bachelor, year) VALUES (:name, :isBachelor, :year)");
        query.bindValue(":name", QString::fromUtf8(kUniName));
        query.bindValue(":isBachelor", true);
        query.bindValue(":year", year);
        if (!query.exec())
            return fail(query);

        query.prepare("SELECT id FROM entry_commisions WHERE uni_name = :name AND is_bachelor = :isBachelor AND year = :year");
        query.bindValue(":name", QString::fromUtf8(kUniName));
        query.bindValue(":isBachelor", true);
        query.bindValue(":year", year);
        if (!query.exec() || !query.next())
            return fail(query);
        const int commisionId = query.value(0).toInt();

        // 2. Columns mapping (no unique constraint in the table, so insert only if empty)
        query.prepare("SELECT COUNT(*) FROM columns_mapping WHERE entry_commision_id = :id");
        query.bindValue(":id", commisionId);
        if (!query.exec() || !query.next())
            return fail(query);

        if (query.value(0).toInt() == 0) {
            query.prepare(
                "INSERT INTO columns_mapping (entry_commision_id, unique_code, score, "
                "achivments_score, subject_one, subject_two, subject_three, "
                "priority_number, consent, competition_group, phone_number, email, FIO, "
                "BVI, faculty_name, isAttended) "
                "VALUES (:id, :v0, :v1, :v2, :v3, :v4, :v5, :v6, :v7, :v8, :v9, :v10, "
                ":v11, :v12, :v13, :v14)");
            query.bindValue(":id", commisionId);
            for (int i = 0; i < 15; ++i)
                query.bindValue(QStringLiteral(":v%1").arg(i), QString::fromUtf8(kColumnsDefaults[i]));
            if (!query.exec())
                return fail(query);
        }

        // 3. KCP (unique constraint makes repeated calls safe)
        query.prepare(
            "INSERT OR IGNORE INTO kcp (entry_commision_id, code, department, "
            "profile_name, study_form, study_type, kcp_count) "
            "VALUES (:id, :code, :department, :profile, :form, :type, :count)");
        for (const KcpRow& row : kKcpDefaults) {
            if (row.year != year)
                continue;
            query.bindValue(":id", commisionId);
            query.bindValue(":code", QString::fromUtf8(row.code));
            query.bindValue(":department", QString::fromUtf8(row.department));
            query.bindValue(":profile", QString::fromUtf8(row.profile));
            query.bindValue(":form", row.studyForm);
            query.bindValue(":type", row.studyType);
            query.bindValue(":count", row.kcpCount);
            if (!query.exec())
                return fail(query);
        }
    }

    if (!m_db.commit()) {
        qCritical() << "SQL ERROR" << "Can not commit transaction:" << m_db.lastError().text();
        m_db.rollback();
        return false;
    }

    qDebug() << "DataBaseManager: default data filled (2025, 2026)";
    return true;
}
