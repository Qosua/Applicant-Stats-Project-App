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
/// @param QmlHelper& qmlHelper
/// @param CacheManager& cacheManager
/// @param TreeViewModel& treeViewModel
/// @param StatsPageModel& statsPageModel
/// @return void
void connectSignals(QmlHelper* qmlHelper, CacheManager* cacheManager, TreeViewModel* treeViewModel, StatsPageModel* statsPageModel)
{
    // Сигнал поступает из qml с информацией нахождении файла таблицы которую надо обработать в CacheManager
    // где будет дальше решено что делать с таблицей
    QObject::connect(qmlHelper, &QmlHelper::sendSignalToProceedTable, cacheManager, &CacheManager::processTable);

    // После успешной обработки таблицы отправляется сигнал sendProceededData с результатом обработки.
    // Результат устанавливается в модель древесного представления
    QObject::connect(cacheManager, &CacheManager::sendProceededData, treeViewModel, &TreeViewModel::setFaculties);

    // После успешной обработки таблицы отправляется сигнал sendProceededData с результатом обработки.
    // Результат устанавливается в модель страниц статистики
    QObject::connect(cacheManager, &CacheManager::sendProceededData, statsPageModel, &StatsPageModel::setFaculties);
}

/// Метод нужен для первичной инициализации CacheManager в другом потоке
/// @param QThread& thread объект потока в который передаём CacheManager
/// @param CacheManager& cacheManager сам CacheManager
/// @return void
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
    // менеджер путей
    if (!AppPathsManager::init())
        return 1;
    // менеджер БД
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
    auto* qmlHelper = new QmlHelper;                 // коллекция методов для qml (не объеденнёных в одну логическую группу)
    auto* cacheManager = new CacheManager;           // менеджер кэша и обработки таблиц
    auto* tablesListModel = new TablesListModel;     // модель списка таблиц для qml
    auto* proxyModel = new QSortFilterProxyModel;    // таже модель что и выше, но с возможностью сортировки содержимого
    auto* treeViewModel = new TreeViewModel;         // модель древесного представления иерархии факультетов и направлений для qml
    auto* statsPageModel = new StatsPageModel;       // модель страниц статистики
    auto* entryModel = new EntryCommisionsListModel; // модель списка доступных правил приёма (приёмных коммисий)
    auto* progressHandler = new ProgressHandler;     // контролер состояния прогресс бара
    auto* themeManager = new ThemeManager;           // мэнэджер визуальной темы

    qmlHelper->setAppVersion("26.01");

    connectSignals(qmlHelper, cacheManager, treeViewModel, statsPageModel);
    moveToThread(cacheThread, cacheManager);

    proxyModel->setSourceModel(tablesListModel);
    proxyModel->setSortRole(TablesListModel::TablesListRoles::tableNameRole);

    //----передача объектов для qml в его контекст (можно воспринимать как глобальную область видимости)
    WindowManager::instance().init();
    WindowManager::instance().addObjectToQmlContext("sortFilterProxyModel", proxyModel);
    WindowManager::instance().addObjectToQmlContext("tablesListModel", tablesListModel);
    WindowManager::instance().addObjectToQmlContext("qmlHelper", qmlHelper);
    WindowManager::instance().addObjectToQmlContext("progressHandler", progressHandler);
    WindowManager::instance().addObjectToQmlContext("treeViewModel", treeViewModel);
    WindowManager::instance().addObjectToQmlContext("statsPageModel", statsPageModel);
    WindowManager::instance().addObjectToQmlContext("entryCommisionsListModel", entryModel);
    WindowManager::instance().addObjectToQmlContext("applicantsListModel", statsPageModel->getApplicantsListModel().get());
    WindowManager::instance().addObjectToQmlContext("Colors", themeManager);
    WindowManager::instance().loadMainWindow();

    int ret = QApplication::exec();

    cacheThread->quit();
    cacheThread->wait();

    return ret;
}
