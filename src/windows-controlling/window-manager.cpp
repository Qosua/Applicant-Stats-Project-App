#include "window-manager.h"

void WindowManager::init(QObject* parent) noexcept
{
    WindowManager::instance().m_engine = std::make_unique<QQmlApplicationEngine>(parent);
    WindowManager::instance().addObjectToQmlContext("windowManager", &WindowManager::instance());
    QQuickStyle::setStyle("Basic");
}

WindowManager& WindowManager::instance() noexcept
{
    static WindowManager windowManager;
    return windowManager;
}

void WindowManager::openNewTableSetterWindow() noexcept
{
    static QQuickWindow* m_tableSetterWindow = nullptr;

    if (m_tableSetterWindow)
    {
        this->setMainWindowShadow(true);
        m_tableSetterWindow->show();
        m_tableSetterWindow->raise();
        m_tableSetterWindow->requestActivate();
        return;
    }

    QQmlComponent component(m_engine.get());
    component.loadFromModule("ApplicantStatsProjectModule", "NewTableSetter");

    m_tableSetterWindow = qobject_cast<QQuickWindow*>(component.create(m_engine->rootContext()));

    if (!m_engine->rootObjects().isEmpty())
    {
        auto mainWindow = qobject_cast<QQuickWindow*>(m_engine->rootObjects().first());
        if (mainWindow)
        {
            m_tableSetterWindow->setTransientParent(mainWindow);
            this->setMainWindowShadow(true);
        }
    }

    m_tableSetterWindow->show();
}

bool WindowManager::isMainWindowShadowed() const noexcept
{
    return m_isMainWindowShadowed;
}

void WindowManager::setMainWindowShadow(bool flag) noexcept
{
    m_isMainWindowShadowed = flag;
    emit currentMainWindowShadowChanged();
}

void WindowManager::addObjectToQmlContext(const QString& nameInQml, QObject* object) const
{
    m_engine->rootContext()->setContextProperty(nameInQml, object);
}

void WindowManager::loadMainWindow()
{
    WindowManager::instance().m_engine->loadFromModule("ApplicantStatsProjectModule", "Main");
}
