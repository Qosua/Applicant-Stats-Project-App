import QtQuick
import QtQuick.Controls
import ApplicantStatsProjectModule

ComboBox {
    id: comboBox

    property var comboBoxModel: []
    property var entryCommisionInfoToSend: []

    currentIndex: 0
    model: comboBoxModel
    valueRole: "entryCommisionNameYearIsBachelor"

    background: Rectangle {
        border.color: (comboBox.popup.visible || comboBox.hovered) ? ThemeManager.accentColor : ThemeManager.borderColor
        border.width: 1
        color: comboBox.hovered ? ThemeManager.surfaceHoverColor : ThemeManager.surfaceColor
        radius: 8

        Behavior on color {
            ColorAnimation {
                duration: 100
            }
        }
    }
    contentItem: Text {
        color: ThemeManager.textSecondaryColor
        elide: Text.ElideRight
        font.pixelSize: 14
        leftPadding: 8
        text: comboBox.currentValue ? comboBox.currentValue[0] + "-" + (comboBox.currentValue[1] ? "Бакалавры" : "Магистры") + "-" + comboBox.currentValue[2] : ""
        verticalAlignment: Text.AlignVCenter
    }
    delegate: ItemDelegate {
        height: 30
        highlighted: comboBox.highlightedIndex === index
        width: comboBox.width

        background: Rectangle {
            color: highlighted ? ThemeManager.surfaceSelectedColor : hovered ? ThemeManager.surfaceHoverColor : ThemeManager.panelColor

            Behavior on color {
                ColorAnimation {
                    duration: 100
                }
            }
        }
        contentItem: Text {
            color: ThemeManager.textSecondaryColor
            elide: Text.ElideRight
            font.pixelSize: 14
            leftPadding: 12
            text: (model.entryCommisionName + "-" + (model.entryCommisionIsBachelor ? "Бакалавры" : "Магистры") + "-" + model.entryCommisionYear)
            verticalAlignment: Text.AlignVCenter
        }

        HoverHandler {
            cursorShape: Qt.PointingHandCursor
        }
    }
    indicator: Text {
        color: ThemeManager.accentMutedColor
        font.pixelSize: 12
        text: comboBox.popup.visible ? "⯅" : "⯆"
        x: comboBox.width - width - 10
        y: comboBox.topPadding + (comboBox.availableHeight - height) / 2
    }
    popup: Popup {
        implicitHeight: contentItem.implicitHeight + 8
        padding: 4
        width: comboBox.width
        y: comboBox.height + 4

        background: Rectangle {
            border.color: ThemeManager.borderColor
            border.width: 1
            color: ThemeManager.panelColor
            radius: 8
        }
        contentItem: ListView {
            clip: true
            currentIndex: comboBox.highlightedIndex
            implicitHeight: contentHeight
            model: comboBox.popup.visible ? comboBox.delegateModel : null
        }
    }
}
