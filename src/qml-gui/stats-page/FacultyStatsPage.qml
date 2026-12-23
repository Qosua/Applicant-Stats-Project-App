import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

Item {
    id: page

    readonly property string facultyName: payload ? (payload.facultyName ?? "") : ""
    property var payload: null
    readonly property var stats: facultyName !== "" ? statsPageModel.facultyStats(facultyName) : null

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12
        visible: stats !== null

        Label {
            color: ThemeManager.textPrimaryColor
            font.pixelSize: 24
            text: facultyName
        }

        Item {
            Layout.fillHeight: true
            Layout.fillWidth: true
        }
    }
}
