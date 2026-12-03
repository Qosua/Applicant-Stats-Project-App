import QtQuick
import QtQuick.Layouts
import QtGraphs
import QtQuick.Controls
import QtQuick.Effects
import ApplicantStatsProjectModule

Button {
    id: root

    property color btnBackgroundColor: "transparent"
    property color btnChoseBackgroundColor: Colors.accentColor
    property color btnHoverBackgroundColor: Colors.surfaceHoverColor
    property color btnIconColor: Colors.iconAltColor
    property int iconHeight: 21
    property string iconSource: ""
    property int iconWidth: 21
    property int radius: 8
    property color textColor: Colors.textPrimaryColor
    property int toolTipDelay: 1000
    property int toolTipPosition: Qt.RightEdge
    property string toolTipText: ""

    background: Rectangle {
        color: {
            if (root.checked) {
                return btnChoseBackgroundColor;
            }
            if (root.pressed) {
                return btnChoseBackgroundColor;
            }
            if (root.hovered) {
                return btnHoverBackgroundColor;
            }
            return root.btnBackgroundColor;
        }
        radius: root.radius

        Behavior on color {
            ColorAnimation {
                duration: 100
            }
        }
    }
    contentItem: RowLayout {
        spacing: root.iconSource !== "" ? 6 : 0

        Image {
            Layout.preferredHeight: root.iconHeight
            Layout.preferredWidth: root.iconSource !== "" ? root.iconWidth : 0
            Layout.alignment: Qt.AlignVCenter
            fillMode: Image.PreserveAspectFit
            source: root.iconSource
            visible: root.iconSource !== ""
        }

        Text {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter

            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter

            color: root.textColor
            text: root.text
            visible: text !== ""
            elide: Text.ElideRight
        }
    }

    ToolTip {
        id: toolTip

        delay: root.toolTipDelay
        text: root.toolTipText
        visible: root.hovered && root.toolTipText !== ""

        background: Rectangle {
            border.color: Colors.borderColor
            color: Colors.cardColor
            radius: 5
        }
        contentItem: Text {
            color: Colors.textPrimaryColor
            font.pixelSize: 15
            text: root.toolTipText
        }
    }
}
