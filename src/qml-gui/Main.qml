import QtQuick
import QtQuick.Layouts
import QtGraphs
import QtQuick.Controls
import ApplicantStatsProjectModule

Window {
    id: window

    property int currentPageIndex: 0

    color: ThemeManager.backgroundColor
    visible: true

    Component.onCompleted: {
        var scr = Qt.application.screens[0];

        console.log("Размер экрана:", scr.width, "x", scr.height);
        console.log("Доступная область:", scr.desktopAvailableWidth, "x", scr.desktopAvailableHeight);

        window.width = scr.width * 0.9;
        window.height = scr.height * 0.85;
        window.minimumWidth = scr.width * 0.3;
        window.minimumHeight = scr.height * 0.25;
        window.x = scr.virtualX + (scr.width - window.width) / 2;
        window.y = scr.virtualY + (scr.height - window.height) / 2;
    }

    LeftTopGradient {
        anchors.fill: parent
        visible: false
    }

    PagesMenu {
        id: pagesMenu

    }

    StackLayout {
        id: pagesStack

        anchors.bottom: statusBar.top
        anchors.bottomMargin: 0
        anchors.left: pagesMenu.right
        anchors.margins: 8
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.topMargin: 10
        currentIndex: window.currentPageIndex

        StatsPage {
            id: splitView

        }

        Rectangle {
            color: "#232b40" //заглушка пока без изменения
        }

        Rectangle {
            color: "#5e2189" //заглушка пока без изменения
        }

        SettingsPage {
            id: settingsPage

        }
    }

    StatusBar {
        id: statusBar

    }

    Rectangle {
        id: dimOverlay

        anchors.fill: parent
        color: ThemeManager.overlayColor
        opacity: 0.45
        visible: windowManager.isMainWindowShadowed

        Behavior on opacity {
            NumberAnimation {
                duration: 150
                easing.type: Easing.OutQuad
            }
        }
    }
}
