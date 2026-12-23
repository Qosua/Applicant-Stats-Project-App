#ifndef APPLICANTSTATSPROJECT_SETTINGSMANAGER_H
#define APPLICANTSTATSPROJECT_SETTINGSMANAGER_H

#include <QObject>
#include <QQmlEngine>
#include <QSettings>
#include <QString>

class SettingsManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool darkTheme READ darkTheme WRITE setDarkTheme NOTIFY darkThemeChanged FINAL)

public:
    explicit SettingsManager(QObject* parent = nullptr);
    ~SettingsManager() override = default;

    SettingsManager(const SettingsManager&) = delete;
    SettingsManager& operator=(const SettingsManager&) = delete;
    SettingsManager(SettingsManager&&) = delete;
    SettingsManager& operator=(SettingsManager&&) = delete;

    // Удобный доступ из C++ кода без передачи указателей
    static SettingsManager& instance();
    static SettingsManager* create(QQmlEngine* qmlEngine, QJSEngine* jsEngine);

    [[nodiscard]] bool darkTheme() const;
    void setDarkTheme(bool enabled);

signals:
    void darkThemeChanged();
    void lastDirectoryChanged();

private:
    QSettings m_settings;
    bool m_darkTheme{false};
};

#endif //APPLICANTSTATSPROJECT_SETTINGSMANAGER_H
