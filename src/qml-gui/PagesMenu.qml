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
    border.color: Colors.borderColor
    border.width: 1
    color: Colors.panelColor
    radius: 10
    width: 190

    component MenuItem : AbstractButton {
        id: itemRoot

        property string iconSource: ""
        property bool isActive: false
        property string toolTipText: ""

        Layout.fillWidth: true
        Layout.preferredHeight: 46
        hoverEnabled: true

        background: Rectangle {
            color: (itemRoot.isActive || itemRoot.hovered) ? Colors.surfaceHoverColor : "transparent"
            radius: 8

            Behavior on color {
                ColorAnimation {
                    duration: 100
                }
            }

            Rectangle {
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                color: Colors.accentColor
                height: parent.height * 0.6
                radius: 2
                visible: itemRoot.isActive
                width: 3
            }
        }

        contentItem: RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 14
            anchors.rightMargin: 14
            spacing: 14

            Item {
                Layout.preferredHeight: 22
                Layout.preferredWidth: 22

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
                    source: rawIcon
                    color: Colors.iconAltColor
                }
            }

            Text {
                Layout.fillWidth: true
                color: Colors.textPrimaryColor
                elide: Text.ElideRight
                font.pixelSize: 16
                font.weight: Font.Normal
                text: itemRoot.text
                verticalAlignment: Text.AlignVCenter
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
                border.color: Colors.borderColor
                color: Colors.cardColor
                radius: 5
            }
            contentItem: Text {
                color: Colors.textPrimaryColor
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
