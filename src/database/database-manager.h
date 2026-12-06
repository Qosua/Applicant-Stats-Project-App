#ifndef APPLICANTSTATSPROJECT_DATABASE_MANAGER_H
#define APPLICANTSTATSPROJECT_DATABASE_MANAGER_H

#include <optional>

#include <QFile>
#include <QHash>
#include <QList>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QString>
#include <QVariantList>

struct EntryCommision
{
    int id = -1;
    QString uniName;
    bool isBachelor = true;
    int year = 0;
};

struct ColumnsMapping
{
    int entryCommisionId = -1;
    QString uniqueCode;
    QString score;
    QString achivmentsScore;
    QString subjectOne;
    QString subjectTwo;
    QString subjectThree;
    QString priorityNumber;
    QString consent;
    QString competitionGroup;
    QString phoneNumber;
    QString email;
    QString fio;
    QString bvi;
    QString facultyName;
    QString isAttended;
};

struct TablePreset
{
    QString tableName;
    int entryCommisionId = -1;
};

struct KcpRecord
{
    int id = -1;
    int entryCommisionId = -1;
    QString code;
    QString department;
    QString profileName;
    int studyForm = 0;
    int studyType = 0;
    int kcpCount = 0;
};

class DataBaseManager
{
public:
    static DataBaseManager& instance();

    bool init();

    QSqlDatabase& db();

    // Read only
    QList<QVariantList> getEntryCommisionsList() const;
    int getEntryCommissionsIndexForTable(const QString& tableName) const;
    bool isTableExist(const QString& tableName) const;
    QList<QString> getEntryCommisionColumnsNamesListFromDb(const QString& name, bool isBachelor, int year) const;

    QSqlQuery* getKCP(const QString& name, const bool& isBachelor, int year) const;

    // Read/Write
    bool changeEntryCommissionsIndexForTable(const QString& tableName, int index);
    void addNewTablePreset(const QString& tableName, int commisionIndex);

    // -----------------------------------------------------------------------
    // CRUD: entry_commisions
    // -----------------------------------------------------------------------
    int createEntryCommision(const EntryCommision& commision);
    std::optional<EntryCommision> getEntryCommision(int id) const;
    QList<EntryCommision> getAllEntryCommisions() const;
    bool updateEntryCommision(const EntryCommision& commision);
    bool deleteEntryCommision(int id);

    // -----------------------------------------------------------------------
    // CRUD: columns_mapping
    // -----------------------------------------------------------------------
    bool createColumnsMapping(const ColumnsMapping& mapping);
    std::optional<ColumnsMapping> getColumnsMapping(int entryCommisionId) const;
    QList<ColumnsMapping> getAllColumnsMappings() const;
    bool updateColumnsMapping(const ColumnsMapping& mapping);
    bool deleteColumnsMapping(int entryCommisionId);

    // -----------------------------------------------------------------------
    // CRUD: current_table_presets
    // -----------------------------------------------------------------------
    bool createTablePreset(const TablePreset& preset);
    std::optional<TablePreset> getTablePreset(const QString& tableName) const;
    QList<TablePreset> getAllTablePresets() const;
    bool updateTablePreset(const TablePreset& preset);
    bool renameTablePreset(const QString& oldName, const QString& newName);
    bool deleteTablePreset(const QString& tableName);

    // -----------------------------------------------------------------------
    // CRUD: kcp
    // -----------------------------------------------------------------------
    int createKcp(const KcpRecord& record);
    std::optional<KcpRecord> getKcpRecord(int id) const;
    QList<KcpRecord> getKcpByCommision(int entryCommisionId) const;
    QList<KcpRecord> getAllKcp() const;
    bool updateKcp(const KcpRecord& record);
    bool deleteKcp(int id);
    bool deleteKcpByCommision(int entryCommisionId);

private:
    DataBaseManager() = default;

    bool createDatabase();

    bool checkOpen() const;

    static QString getQueryText(const QString& fileName);
    bool fillDefaultData();

    QSqlDatabase m_db;
};

#endif // APPLICANTSTATSPROJECT_DATABASE_MANAGER_H
