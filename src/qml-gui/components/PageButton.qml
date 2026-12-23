import QtQuick
import QtQuick.Layouts
import QtGraphs
import QtQuick.Controls
import QtQuick.Effects
import ApplicantStatsProjectModule

Button {
    id: root

    property color btnBackgroundColor: "transparent"
    property color btnChoseBackgroundColor: ThemeManager.accentColor
    property color btnHoverBackgroundColor: ThemeManager.surfaceHoverColor
    property color btnIconColor: ThemeManager.iconAltColor
    property string btnIconSource: ""
    property int btnToolTipDelay: 1
    property string btnToolTipName: ""
    property int iconSize: 21
    property bool isBtnChecked: false

    function defineColor(hovered, chose) {
        if (chose)
            return btnChoseBackgroundColor;

        if (hovered)
            return btnHoverBackgroundColor;

        return btnBackgroundColor;
    }

    antialiasing: true
    flat: true
    hoverEnabled: true
    icon.color: btnIconColor
    icon.height: iconSize
    icon.source: btnIconSource
    icon.width: iconSize

    Rectangle {
        anchors.fill: parent
        color: {
            return defineColor(parent.hovered, parent.isBtnChecked);
        }
        radius: 8

        Behavior on color {
            ColorAnimation {
                duration: 100
            }
        }
    }

    ///////////////////////////////////////////////////////////////////////////////

    HoverHandler {
        id: hover

        cursorShape: Qt.PointingHandCursor
    }

    ToolTip {
        delay: btnToolTipDelay
        visible: {
            return hover.hovered && root.btnToolTipName !== "";
        }
        x: parent.width + 6
        y: (parent.height - height) / 2

        background: Rectangle {
            id: rect

            border.color: ThemeManager.borderColor
            color: ThemeManager.cardColor
            radius: 5

            Behavior on color {
                ColorAnimation {
                    duration: 100
                }
            }
        }
        contentItem: Text {
            color: ThemeManager.textPrimaryColor
            font.pixelSize: 15
            text: btnToolTipName
        }
    }
}
