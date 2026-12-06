#ifndef APPLICANTSTATSPROJECT_WINDOWMANAGER_H
#define APPLICANTSTATSPROJECT_WINDOWMANAGER_H

#include <QObject>
#include <QPointer>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>

#include "src/app-utils/qml-helper.h"

class WindowManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        bool isMainWindowShadowed READ isMainWindowShadowed WRITE setMainWindowShadow NOTIFY
        currentMainWindowShadowChanged)

public:
    static WindowManager& instance() noexcept;
    static void init(QObject* parent = nullptr) noexcept;
    void addObjectToQmlContext(const QString& nameInQml, QObject* object) const;
    static void loadMainWindow();

    Q_INVOKABLE
    void openNewTableSetterWindow() noexcept;

    [[nodiscard]] bool isMainWindowShadowed() const noexcept;

    void setMainWindowShadow(bool flag) noexcept;

    signals :
    
    void currentMainWindowShadowChanged();

private:
    WindowManager() noexcept = default;

    std::unique_ptr<QQmlApplicationEngine> m_engine = nullptr;
    bool m_isMainWindowShadowed = false;
};

#endif // APPLICANTSTATSPROJECT_WINDOWMANAGER_H