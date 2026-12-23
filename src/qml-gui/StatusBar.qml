import QtQuick
import QtQuick.Layouts
import QtGraphs
import QtQuick.Controls
import ApplicantStatsProjectModule

Rectangle {
    id: statusBar

    anchors.bottom: parent.bottom
    anchors.left: parent.left
    anchors.leftMargin: 15
    anchors.right: parent.right
    anchors.rightMargin: 15
    anchors.topMargin: 5
    color: ThemeManager.backgroundColor
    height: 30

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 10
        anchors.rightMargin: 10
        spacing: 50

        Text {
            id: pathText

            property var arr: qmlHelper.currentTablePath.split("/")

            Layout.preferredWidth: parent.width / 5
            color: ThemeManager.textSecondaryColor
            elide: Text.ElideMiddle
            font.pointSize: 11
            text: (arr.length && arr[arr.length - 1] !== "" ? "Таблица: " + arr[arr.length - 1] : "Файл не выбран")
        }

        Item {
            Layout.fillWidth: true
        }

        ProgressContainer {
            Layout.alignment: Qt.AlignCenter
            Layout.preferredHeight: parent.height

            barWidth: mainWindow.width * 0.4

            active: progressHandler.active
            progress: progressHandler.progress
            processName: progressHandler.processName
            processMessage: progressHandler.processMessage

            textColor: ThemeManager.textMutedColor
            trackColor: ThemeManager.surfaceColor
            fillColor: ThemeManager.accentColor
        }


        Item {
            Layout.fillWidth: true
        }

        Text {
            Layout.preferredWidth: parent.width / 5
            Layout.alignment: Qt.AlignRight
            color: ThemeManager.textSecondaryColor
            font.pointSize: 11
            horizontalAlignment: Text.AlignRight
            text: "Версия: " + qmlHelper.appVersion
        }
    }
}
