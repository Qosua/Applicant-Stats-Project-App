#include <windows.h>

#include <QApplication>
#include <QQuickStyle>
#include <QSortFilterProxyModel>
#include <QThread>

#include "admission-process/cache-manager.h"
#include "app-utils/app-paths-manager.h"
#include "app-utils/logger.h"
#include "app-utils/qml-helper.h"
#include "database/database-manager.h"
#include "models/entry-commisions-list-model.h"
#include "models/stats-page-model.h"
#include "models/tables-list-model.h"
#include "models/tree-view-model.h"
#include "theme-managging/theme-manager.h"
#include "windows-controlling/progress-handler.h"
#include "windows-controlling/window-manager.h"

/// Метод нужен просто для компактности кода
void connectSignals(
    QmlHelper* qmlHelper,
    CacheManager* cacheManager,
    TreeViewModel* treeViewModel,
    StatsPageModel* statsPageModel,
    ProgressHandler* progressHandler)
{
    // Сигнал поступает из qml с информацией о файле таблицы, которую надо обработать в CacheManager
    QObject::connect(qmlHelper, &QmlHelper::sendSignalToProceedTable, cacheManager, &CacheManager::processTable);

    // После успешной обработки таблицы отправляется сигнал sendProceededData с результатом обработки.
    // Результат устанавливается в модель древесного представления
    QObject::connect(cacheManager, &CacheManager::sendProceededData, treeViewModel, &TreeViewModel::setFaculties);

    // Результат устанавливается в модель страниц статистики
    QObject::connect(cacheManager, &CacheManager::sendProceededData, statsPageModel, &StatsPageModel::setFaculties);

    // Потокобезопасное обновление состояния прогресс-бара в UI-потоке из фонового потока cacheThread
    QObject::connect(cacheManager, &CacheManager::progressChanged, progressHandler, &ProgressHandler::setProgress);
    QObject::connect(cacheManager, &CacheManager::progressAdded, progressHandler, &ProgressHandler::addProgressValue);
    QObject::connect(cacheManager, &CacheManager::progressMessageChanged, progressHandler, &ProgressHandler::setProcessMessage);
    QObject::connect(cacheManager, &CacheManager::processActiveChanged, progressHandler, &ProgressHandler::setActive);
}

/// Метод нужен для первичной инициализации CacheManager в другом потоке
void moveToThread(QThread* thread, CacheManager* cacheManager)
{
    cacheManager->moveToThread(thread);

    // Инициализация объекта в потоке после старта самого потока
    QObject::connect(thread, &QThread::started, cacheManager, &CacheManager::init);

    thread->start();
}

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    //----Системные утилиты------------------------------------------
    if (!AppPathsManager::init())
        return 1;
    if (!DataBaseManager::instance().init())
        return 1;

    // Система логирования
    Logger::initLog();
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    qInstallMessageHandler(Logger::logHandler);

    //----Поток кэша-------------------------------------------------
    auto* cacheThread = new QThread;

    //----Компоненты логики и представления--------------------------
    auto* qmlHelper = new QmlHelper(&app);
    auto* cacheManager = new CacheManager;
    auto* tablesListModel = new TablesListModel(&app);
    auto* proxyModel = new QSortFilterProxyModel(&app);
    auto* treeViewModel = new TreeViewModel(&app);
    auto* statsPageModel = new StatsPageModel(&app);
    auto* entryModel = new EntryCommisionsListModel(&app);
    auto* progressHandler = new ProgressHandler(&app);
    auto* themeManager = new ThemeManager(&app);

    qmlHelper->setAppVersion("26.01");

    connectSignals(qmlHelper, cacheManager, treeViewModel, statsPageModel, progressHandler);
    moveToThread(cacheThread, cacheManager);

    proxyModel->setSourceModel(tablesListModel);
    proxyModel->setSortRole(TablesListModel::TablesListRoles::tableNameRole);

    //----Передача объектов для qml в его контекст-------------------
    WindowManager::init();
    WindowManager::instance().addObjectToQmlContext("sortFilterProxyModel", proxyModel);
    WindowManager::instance().addObjectToQmlContext("tablesListModel", tablesListModel);
    WindowManager::instance().addObjectToQmlContext("qmlHelper", qmlHelper);
    WindowManager::instance().addObjectToQmlContext("progressHandler", progressHandler);
    WindowManager::instance().addObjectToQmlContext("treeViewModel", treeViewModel);
    WindowManager::instance().addObjectToQmlContext("statsPageModel", statsPageModel);
    WindowManager::instance().addObjectToQmlContext("entryCommisionsListModel", entryModel);
    WindowManager::instance().addObjectToQmlContext("applicantsListModel", statsPageModel->getApplicantsListModel().get());
    WindowManager::instance().addObjectToQmlContext("Colors", themeManager);
    WindowManager::loadMainWindow();

    qDebug() << "Main thread:" << QApplication::instance()->thread() << "Cache thread:" << QThread::currentThread();

    int ret = QApplication::exec();

    cacheThread->quit();
    cacheThread->wait();

    return ret;
}
