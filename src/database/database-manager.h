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

/// Приёмная комиссия (строка таблицы entry_commisions)
struct EntryCommision
{
    int id = -1;            // id записи (-1, пока запись не сохранена в БД)
    QString uniName;        // название вуза
    bool isBachelor = true; // true - бакалавриат, false - иной уровень
    int year = 0;           // год приёма
};

/// Названия колонок входной таблицы для комиссии (строка таблицы columns_mapping, одна на комиссию)
struct ColumnsMapping
{
    int entryCommisionId = -1; // id комиссии, которой принадлежит соответствие
    QString uniqueCode;        // колонка уникального кода
    QString score;             // колонка суммы баллов
    QString achivmentsScore;   // колонка баллов за индивидуальные достижения
    QString subjectOne;        // колонка первого предмета
    QString subjectTwo;        // колонка второго предмета
    QString subjectThree;      // колонка третьего предмета
    QString priorityNumber;    // колонка приоритета
    QString consent;           // колонка согласия на зачисление
    QString competitionGroup;  // колонка конкурсной группы
    QString phoneNumber;       // колонка телефона
    QString email;             // колонка e-mail
    QString fio;               // колонка ФИО
    QString bvi;               // колонка признака "без вступительных испытаний"
    QString facultyName;       // колонка подразделения (факультета)
    QString isAttended;        // колонка признака участия в конкурсе
};

/// Пресет таблицы: какая комиссия выбрана для таблицы (строка таблицы current_table_presets)
struct TablePreset
{
    QString tableName;         // имя таблицы, ключ записи
    int entryCommisionId = -1; // id выбранной для таблицы комиссии
};

/// Контрольные цифры приёма по направлению (строка таблицы kcp)
struct KcpRecord
{
    int id = -1;               // id записи (-1, пока запись не сохранена в БД)
    int entryCommisionId = -1; // id комиссии, к которой относится запись
    QString code;              // код направления
    QString department;        // подразделение (факультет)
    QString profileName;       // название профиля
    int studyForm = 0;         // форма обучения
    int studyType = 0;         // тип места (вид конкурса)
    int kcpCount = 0;          // количество мест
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

    //----CRUD: entry_commisions-------------------------------------
    /// Создаёт новую приёмную комиссию
    /// @param const EntryCommision& commision данные комиссии (поле id игнорируется, id назначает БД)
    /// @return int id созданной комиссии или -1 при ошибке (например, такая комиссия уже существует)
    int createEntryCommision(const EntryCommision& commision);
    /// Возвращает приёмную комиссию по id
    /// @param int id идентификатор комиссии
    /// @return std::optional<EntryCommision> комиссия или std::nullopt, если она не найдена или запрос
    ///         завершился ошибкой
    std::optional<EntryCommision> getEntryCommision(int id) const;
    /// Возвращает все приёмные комиссии, отсортированные по году и названию вуза
    /// @return QList<EntryCommision>
    QList<EntryCommision> getAllEntryCommisions() const;
    /// Обновляет название вуза, уровень обучения и год у комиссии
    /// @param const EntryCommision& commision новые данные, поле id определяет изменяемую комиссию
    /// @return bool true, если комиссия найдена и обновлена
    bool updateEntryCommision(const EntryCommision& commision);
    /// Удаляет комиссию вместе со связанными записями kcp, columns_mapping и пресетами таблиц
    /// (одна транзакция)
    /// @param int id идентификатор удаляемой комиссии
    /// @return bool true, если комиссия удалена; при ошибке все изменения откатываются
    bool deleteEntryCommision(int id);

    //----CRUD: columns_mapping--------------------------------------
    /// Создаёт соответствие колонок для комиссии (на одну комиссию допускается только одно соответствие)
    /// @param const ColumnsMapping& mapping названия колонок, поле entryCommisionId указывает комиссию
    /// @return bool false при ошибке или если соответствие для этой комиссии уже существует
    bool createColumnsMapping(const ColumnsMapping& mapping);
    /// Возвращает соответствие колонок комиссии
    /// @param int entryCommisionId идентификатор комиссии
    /// @return std::optional<ColumnsMapping> соответствие или std::nullopt, если оно не найдено или запрос
    ///         завершился ошибкой
    std::optional<ColumnsMapping> getColumnsMapping(int entryCommisionId) const;
    /// Возвращает соответствия колонок всех комиссий, отсортированные по id комиссии
    /// @return QList<ColumnsMapping>
    QList<ColumnsMapping> getAllColumnsMappings() const;
    /// Перезаписывает все названия колонок у соответствия комиссии
    /// @param const ColumnsMapping& mapping новые названия, поле entryCommisionId определяет изменяемое
    ///        соответствие
    /// @return bool true, если соответствие найдено и обновлено
    bool updateColumnsMapping(const ColumnsMapping& mapping);
    /// Удаляет соответствие колонок комиссии
    /// @param int entryCommisionId идентификатор комиссии
    /// @return bool true, если запись была удалена
    bool deleteColumnsMapping(int entryCommisionId);

    //----CRUD: current_table_presets--------------------------------
    /// Создаёт пресет таблицы, привязывая её к комиссии
    /// @param const TablePreset& preset имя таблицы и id выбранной комиссии
    /// @return bool false при ошибке (например, пресет с таким именем уже существует)
    bool createTablePreset(const TablePreset& preset);
    /// Возвращает пресет таблицы по её имени
    /// @param const QString& tableName имя таблицы
    /// @return std::optional<TablePreset> пресет или std::nullopt, если он не найден или запрос завершился
    ///         ошибкой
    std::optional<TablePreset> getTablePreset(const QString& tableName) const;
    /// Возвращает все пресеты таблиц, отсортированные по имени таблицы
    /// @return QList<TablePreset>
    QList<TablePreset> getAllTablePresets() const;
    /// Меняет комиссию у существующего пресета таблицы (для смены имени таблицы есть renameTablePreset)
    /// @param const TablePreset& preset имя таблицы определяет пресет, entryCommisionId - новая комиссия
    /// @return bool true, если пресет найден и обновлён
    bool updateTablePreset(const TablePreset& preset);
    /// Переименовывает пресет таблицы
    /// @param const QString& oldName текущее имя таблицы
    /// @param const QString& newName новое имя таблицы
    /// @return bool true, если пресет найден и переименован
    bool renameTablePreset(const QString& oldName, const QString& newName);
    /// Удаляет пресет таблицы
    /// @param const QString& tableName имя таблицы
    /// @return bool true, если пресет был удалён
    bool deleteTablePreset(const QString& tableName);

    //----CRUD: kcp--------------------------------------------------
    /// Создаёт запись контрольных цифр приёма
    /// @param const KcpRecord& record данные записи (поле id игнорируется, id назначает БД)
    /// @return int id созданной записи или -1 при ошибке (например, такая запись уже существует)
    int createKcp(const KcpRecord& record);
    /// Возвращает запись контрольных цифр приёма по id
    /// @param int id идентификатор записи
    /// @return std::optional<KcpRecord> запись или std::nullopt, если она не найдена или запрос завершился
    ///         ошибкой
    std::optional<KcpRecord> getKcpRecord(int id) const;
    /// Возвращает все записи контрольных цифр приёма одной комиссии
    /// @param int entryCommisionId идентификатор комиссии
    /// @return QList<KcpRecord> записи, отсортированные по подразделению, коду, профилю, форме и типу
    QList<KcpRecord> getKcpByCommision(int entryCommisionId) const;
    /// Возвращает все записи контрольных цифр приёма всех комиссий
    /// @return QList<KcpRecord>
    QList<KcpRecord> getAllKcp() const;
    /// Обновляет запись контрольных цифр приёма
    /// @param const KcpRecord& record новые данные, поле id определяет изменяемую запись
    /// @return bool true, если запись найдена и обновлена
    bool updateKcp(const KcpRecord& record);
    /// Удаляет запись контрольных цифр приёма
    /// @param int id идентификатор записи
    /// @return bool true, если запись была удалена
    bool deleteKcp(int id);
    /// Удаляет все записи контрольных цифр приёма комиссии
    /// @param int entryCommisionId идентификатор комиссии
    /// @return bool true, если запрос выполнен (отсутствие записей не считается ошибкой)
    bool deleteKcpByCommision(int entryCommisionId);

private:
    DataBaseManager() = default;

    bool createDatabase();

    /// Проверяет, что соединение с БД открыто; если нет - пишет ошибку в лог
    /// @return bool true, если соединение открыто
    bool checkOpen() const;

    static QString getQueryText(const QString& fileName);
    bool fillDefaultData();

    QSqlDatabase m_db;
};

#endif // APPLICANTSTATSPROJECT_DATABASE_MANAGER_H
