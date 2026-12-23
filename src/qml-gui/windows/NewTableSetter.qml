import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import ApplicantStatsProjectModule
import QtQuick.Effects

Window {
    id: dialog

    signal accepted(string tablePath, string tableName, string preset)
    signal canceled

    color: "transparent"
    flags: Qt.Dialog | Qt.FramelessWindowHint
    height: 320
    modality: Qt.ApplicationModal
    title: "Настройки таблицы"
    width: 480

    Component.onCompleted: {
        x = Screen.virtualX + (Screen.width - width) / 2;
        y = Screen.virtualY + (Screen.height - height) / 2;
    }
    onAccepted: (tablePath, tableName, preset) => {
        console.log(tablePath, tableName, preset);
        qmlHelper.addTableToAppDataAndDB(tablePath, tableName, preset);
        qmlHelper.addTableToAppDataAndDB(tablePath, tableName, preset);
    }

    Shortcut {
        sequence: "Escape"

        onActivated: {
            windowManager.isMainWindowShadowed = false;
            dialog.canceled();
            dialog.close();
        }
    }

    Rectangle {
        id: shadowSource

        anchors.fill: bg
        color: "black"
        layer.enabled: true
        radius: bg.radius + 8
        visible: false
    }

    MultiEffect {
        anchors.fill: shadowSource
        shadowBlur: 1.3
        shadowColor: ThemeManager.overlayColor
        shadowEnabled: true
        shadowHorizontalOffset: 9
        shadowOpacity: 0.3
        shadowVerticalOffset: 9
        source: shadowSource
    }

    Rectangle {
        id: bg

        anchors.fill: parent
        anchors.margins: 10
        border.color: ThemeManager.borderColor
        border.width: 1
        color: ThemeManager.panelColor
        radius: 8

        ColumnLayout {
            id: contentColumn

            anchors.fill: parent
            spacing: 0

            Rectangle {
                id: titleBar

                Layout.fillWidth: true
                Layout.preferredHeight: 46
                color: "transparent"

                MouseArea {
                    property point clickPos

                    anchors.fill: parent

                    onPositionChanged: mouse => {
                        dialog.x += mouse.x - clickPos.x;
                        dialog.y += mouse.y - clickPos.y;
                    }
                    onPressed: mouse => clickPos = Qt.point(mouse.x, mouse.y)
                }

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 18
                    anchors.rightMargin: 10
                    spacing: 10

                    Label {
                        Layout.fillWidth: true
                        color: ThemeManager.textPrimaryColor
                        font.pixelSize: 18
                        font.weight: Font.Medium
                        text: "Настройки таблицы"
                    }

                    CloseButton {
                        onClicked: {
                            windowManager.isMainWindowShadowed = false;
                            dialog.canceled();
                            dialog.close();
                        }
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 1
                color: ThemeManager.borderColor
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.margins: 22
                spacing: 18

                FieldRow {
                    label: "Путь таблицы"

                    StyledField {
                        id: pathField

                        Layout.fillWidth: true
                        placeholderText: "Файл не выбран"
                        readOnly: true
                        text: qmlHelper.droppedTablePath
                    }
                }

                FieldRow {
                    label: "Имя таблицы"

                    StyledField {
                        id: nameField

                        Layout.fillWidth: true
                        placeholderText: "Напишите здесь новое имя таблицы"
                        text: qmlHelper.droppedTableName
                    }
                }

                FieldRow {
                    label: "Пресет"

                    CustomComboBox {
                        id: presetCombo

                        Layout.fillWidth: true
                        comboBoxModel: entryCommisionsListModel
                        implicitHeight: 34
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                color: ThemeManager.borderColor
                implicitHeight: 1
            }

            Item {
                Layout.fillHeight: true
                Layout.fillWidth: true
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.margins: 8
                spacing: 8

                Item {
                    Layout.fillWidth: true
                }

                DialogButton {
                    enabled: nameField.text.length > 0
                    primary: true
                    text: "Подтвердить"

                    onClicked: {
                        dialog.accepted(pathField.text, nameField.text, presetCombo.currentIndex);
                        dialog.close();
                        windowManager.isMainWindowShadowed = false;
                    }
                }

                DialogButton {
                    text: "Отмена"

                    onClicked: {
                        dialog.canceled();
                        dialog.close();
                        windowManager.isMainWindowShadowed = false;
                    }
                }
            }
        }
    }

    component CloseButton: Rectangle {
        id: cb

        signal clicked

        color: cbHover.hovered ? ThemeManager.errorHoverBgColor : "transparent"
        implicitHeight: 36
        implicitWidth: 36
        radius: 7

        Behavior on color {
            ColorAnimation {
                duration: 100
            }
        }

        Text {
            anchors.centerIn: parent
            color: cbHover.hovered ? ThemeManager.textErrorColor : ThemeManager.textMutedColor
            font.pixelSize: 18
            text: "✕"
        }

        HoverHandler {
            id: cbHover

            cursorShape: Qt.PointingHandCursor
        }

        TapHandler {
            onTapped: cb.clicked()
        }
    }
    component DialogButton: Button {
        id: btn

        property bool primary: false

        flat: true
        hoverEnabled: true
        implicitHeight: 34
        implicitWidth: Math.max(104, btnText.implicitWidth + 34)

        background: Rectangle {
            border.color: ThemeManager.surfaceHoverColor
            border.width: btn.primary ? 0 : 1
            color: !btn.enabled ? ThemeManager.surfaceColor : btn.primary ? (btn.down ? ThemeManager.accentPressedColor : btn.hovered ? ThemeManager.accentHoverColor : ThemeManager.accentColor) : (btn.down ? ThemeManager.surfaceColor : btn.hovered ? ThemeManager.surfaceHoverColor : ThemeManager.surfaceColor)
            radius: 8

            Behavior on color {
                ColorAnimation {
                    duration: 100
                }
            }
        }
        contentItem: Text {
            id: btnText

            color: !btn.enabled ? ThemeManager.textFaintColor : (btn.primary ? ThemeManager.textOnAccentColor : ThemeManager.textSecondaryColor)
            font.pixelSize: 14
            font.weight: btn.primary ? Font.Medium : Font.Normal
            horizontalAlignment: Text.AlignHCenter
            text: btn.text
            verticalAlignment: Text.AlignVCenter
        }

        HoverHandler {
            cursorShape: btn.enabled ? Qt.PointingHandCursor : Qt.ArrowCursor
        }
    }
    component FieldRow: RowLayout {
        property string label: ""

        Layout.fillWidth: true
        spacing: 16

        Label {
            Layout.alignment: Qt.AlignVCenter
            Layout.preferredWidth: 150
            color: ThemeManager.textSecondaryColor
            font.pixelSize: 16
            text: parent.label
        }
    }
    component StyledField: TextField {
        id: tf

        color: ThemeManager.textPrimaryColor
        font.pixelSize: 14
        leftPadding: 12
        placeholderTextColor: ThemeManager.textPlaceholderColor
        rightPadding: 12
        selectByMouse: true

        background: Rectangle {
            border.color: tf.activeFocus ? ThemeManager.accentColor : (tf.hovered ? ThemeManager.surfaceHoverColor : ThemeManager.borderColor)
            border.width: 1
            color: tf.hovered ? ThemeManager.surfaceHoverColor : ThemeManager.surfaceColor
            implicitHeight: 34
            radius: 8

            Behavior on color {
                ColorAnimation {
                    duration: 100
                }
            }
        }
    }
}
