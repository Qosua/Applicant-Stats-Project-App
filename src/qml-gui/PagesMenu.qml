import QtQuick
import QtQuick.Layouts
import QtGraphs
import QtQuick.Controls
import QtQuick.Effects
import ApplicantStatsProjectModule
import Qt5Compat.GraphicalEffects

Rectangle {
    id: pagesMenu

    anchors.bottom: statusBar.top
    anchors.bottomMargin: 0
    anchors.left: parent.left
    anchors.margins: 10
    anchors.top: parent.top
    border.color: ThemeManager.borderColor
    border.width: 1
    color: ThemeManager.panelColor
    radius: 10
    width: 170

    component MenuItem : Button {
        id: itemRoot

        property string iconSource: ""
        property bool isActive: false
        property string subtitle: ""
        property string toolTipText: ""

        Layout.fillWidth: true
        flat: false
        hoverEnabled: true
        implicitHeight: subtitle !== "" ? 56 : 44

        background: Rectangle {
            border.color: itemRoot.isActive ? ThemeManager.accentColor : "transparent"
            border.width: 1
            color: itemRoot.isActive ? ThemeManager.surfaceSelectedColor : itemRoot.hovered ? ThemeManager.surfaceHoverColor : "transparent"
            radius: 6

            Behavior on color {
                ColorAnimation {
                    duration: 100
                }
            }

            // Акцентная полоска слева у выбранного пункта
            Rectangle {
                anchors.left: parent.left
                anchors.leftMargin: 6
                anchors.verticalCenter: parent.verticalCenter
                color: ThemeManager.accentColor
                height: itemRoot.isActive ? parent.height - 20 : 0
                radius: 2
                width: 3

                Behavior on height {
                    NumberAnimation {
                        duration: 120
                        easing.type: Easing.OutQuad
                    }
                }
            }
        }

        contentItem: RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 18
            anchors.rightMargin: 10
            spacing: 12

            Item {
                Layout.preferredHeight: 22
                Layout.preferredWidth: 22
                visible: itemRoot.iconSource !== ""

                Image {
                    id: rawIcon
                    anchors.fill: parent
                    fillMode: Image.PreserveAspectFit
                    source: itemRoot.iconSource
                    sourceSize: Qt.size(22, 22)
                    visible: false // Скрываем оригинал
                }

                ColorOverlay {
                    anchors.fill: rawIcon
                    color: ThemeManager.iconAltColor
                    source: rawIcon
                }
            }

            Column {
                Layout.fillWidth: true
                spacing: 2

                Text {
                    color: ThemeManager.textPrimaryColor
                    elide: Text.ElideRight
                    font.pixelSize: 15
                    font.weight: itemRoot.isActive ? Font.DemiBold : Font.Normal
                    text: itemRoot.text
                    width: parent.width
                }

                Text {
                    color: itemRoot.isActive ? ThemeManager.textSecondaryColor : ThemeManager.textMutedColor
                    elide: Text.ElideRight
                    font.pixelSize: 12
                    text: itemRoot.subtitle
                    visible: text !== ""
                    width: parent.width
                }
            }
        }

        HoverHandler {
            id: hoverHandler
            cursorShape: Qt.PointingHandCursor
        }

        ToolTip {
            delay: 400
            visible: hoverHandler.hovered && itemRoot.toolTipText !== ""
            x: parent.width + 8
            y: (parent.height - height) / 2

            background: Rectangle {
                border.color: ThemeManager.borderColor
                color: ThemeManager.cardColor
                radius: 5
            }
            contentItem: Text {
                color: ThemeManager.textPrimaryColor
                font.pixelSize: 14
                text: itemRoot.toolTipText
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 6

        MenuItem {
            iconSource: "qrc:/resources/icons/stats.png"
            isActive: window.currentPageIndex === 0
            text: "Статистика"
            onClicked: window.currentPageIndex = 0
        }

        MenuItem {
            iconSource: "qrc:/resources/icons/menu-burger.png"
            isActive: window.currentPageIndex === 1
            text: "Шаблоны"
            onClicked: window.currentPageIndex = 1
        }

        MenuItem {
            iconSource: "qrc:/resources/icons/menu-burger.png"
            isActive: window.currentPageIndex === 2
            text: "Отчёты"
            onClicked: window.currentPageIndex = 2
        }

        Item {
            Layout.fillHeight: true
        }

        MenuItem {
            iconSource: "qrc:/resources/icons/settings.png"
            isActive: window.currentPageIndex === 3
            text: "Настройки"
            onClicked: window.currentPageIndex = 3
        }
    }
}
