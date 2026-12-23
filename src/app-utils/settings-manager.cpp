#include "settings-manager.h"

namespace {
constexpr auto kDarkThemeKey = "ui/darkTheme";
} // namespace

SettingsManager::SettingsManager(QObject* parent)
    : QObject(parent)
    , m_darkTheme(m_settings.value(QLatin1StringView(kDarkThemeKey), false).toBool())
{}

SettingsManager& SettingsManager::instance()
{
    static SettingsManager inst;
    return inst;
}

// Фабричный метод, который QML-движок вызовет автоматически при первом обращении к синглтону
SettingsManager* SettingsManager::create(QQmlEngine* qmlEngine, QJSEngine* jsEngine)
{
    Q_UNUSED(qmlEngine)
    Q_UNUSED(jsEngine)

    SettingsManager* inst = &instance();
    // Запрещаем QML-движку удалять синглтон при сборке мусора
    QQmlEngine::setObjectOwnership(inst, QQmlEngine::CppOwnership);
    return inst;
}

bool SettingsManager::darkTheme() const
{
    return m_darkTheme;
}

void SettingsManager::setDarkTheme(bool enabled)
{
    if (m_darkTheme == enabled)
        return;

    m_darkTheme = enabled;
    m_settings.setValue(QLatin1StringView(kDarkThemeKey), m_darkTheme);
    emit darkThemeChanged();
}