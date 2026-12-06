#include "qml-helper.h"

#include <QDesktopServices>
#include <QFile>
#include <QFileDialog>
#include <QUrl>

#include "app-paths-manager.h"

QmlNotifier::QmlNotifier(QObject *parent) : QObject(parent) {}

void QmlNotifier::openFolder(const QString &path) {
    QDesktopServices::openUrl(QUrl::fromLocalFile(path));
}

void QmlNotifier::openAppCacheFolder() {
    qDebug() << "openAppCacheFolder";
    QDesktopServices::openUrl(QUrl(AppPathsManager::cachePath));
}

void QmlNotifier::addNewTableFromExploler() {

    QFileDialog fileDialog;
    fileDialog.setDirectory(AppPathsManager::downloadPath);

    QString src = fileDialog.getOpenFileName(nullptr, "", AppPathsManager::downloadPath,
                                             "Выберите таблицу (*.xlsx)");
    if (!src.isEmpty())
        addNewTable(src);
}

void QmlNotifier::addNewTable(const QString &tableFullPath) {

    QFileInfo src(tableFullPath);

    if (!src.exists(tableFullPath) or !src.isFile()) {
        qWarning() << "File does not exist";
        return;
    }

    if (src.suffix() != "xlsx") {
        qWarning() << "File is not a .xlsx file";
        return;
    }

    setDroppedTablePath(tableFullPath);
    setDroppedTableName(tableFullPath.split("/").last());

    WindowManager::instance().openNewTableSetterWindow();

}

void QmlNotifier::addTableToAppDataAndDB(QString tablePath, QString tableName, int currentCommisionIndex) {

    QString dest = AppPathsManager::tablesStoragePath + "/" + tablePath.split('/').last();

    if (QFile::exists(dest))
        QFile::remove(dest);

    dest = AppPathsManager::tablesStoragePath + "/" + tableName;

    QFile::copy(tablePath, dest);

    DataBaseManager::instance().addNewTablePreset(tableName, currentCommisionIndex);

}

QString QmlNotifier::currentTablePath() const { return m_currentTablePath; }

QString QmlNotifier::appVersion() const { return m_version; }

QString QmlNotifier::droppedTablePath() const {
    return m_droppedTablePath;
}

QString QmlNotifier::droppedTableName() const {
    return m_droppedTableName;
}

void QmlNotifier::setCurrentTablePath(const QString &path) {
    if (m_currentTablePath == path)
        return;
    m_currentTablePath = path;
    emit currentTablePathChanged();
}

void QmlNotifier::setAppVersion(const QString &version) { m_version = version; }

void QmlNotifier::setDroppedTablePath(const QString &path) {
    if (m_droppedTablePath == path)
        return;
    m_droppedTablePath = path;
    emit droppedTablePathChanged();
}

void QmlNotifier::setDroppedTableName(const QString &name) {
    if (m_droppedTableName == name)
        return;
    m_droppedTableName = name;
    emit droppedTablePathChanged();
}
