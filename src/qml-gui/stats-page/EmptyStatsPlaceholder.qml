import QtQuick
import QtQuick.Layouts
import QtGraphs
import QtQuick.Controls
import ApplicantStatsProjectModule

Rectangle {
    id: placeHolder

    property var payload: null

    color: "transparent"

    Rectangle {
        anchors.centerIn: parent
        border.color: Colors.accentLightColor
        border.width: 1
        color: "transparent"
        height: 340
        opacity: 0.16
        radius: width / 2
        width: 340

        SequentialAnimation on scale {
            loops: Animation.Infinite

            NumberAnimation {
                duration: 2600
                easing.type: Easing.InOutSine
                from: 0.94
                to: 1.06
            }

            NumberAnimation {
                duration: 2600
                easing.type: Easing.InOutSine
                from: 1.06
                to: 0.94
            }
        }
    }

    Rectangle {
        anchors.centerIn: parent
        border.color: Colors.accentLightColor
        border.width: 1
        color: "transparent"
        height: 230
        opacity: 0.32
        radius: width / 2
        width: 230

        SequentialAnimation on scale {
            loops: Animation.Infinite

            NumberAnimation {
                duration: 2200
                easing.type: Easing.InOutSine
                from: 1.06
                to: 0.94
            }

            NumberAnimation {
                duration: 2200
                easing.type: Easing.InOutSine
                from: 0.94
                to: 1.06
            }
        }
    }

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 14

        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            Layout.bottomMargin: 10
            Layout.preferredHeight: 100
            Layout.preferredWidth: 100
            border.color: Colors.borderColor
            border.width: 1
            color: Colors.cardColor
            radius: 22

            Item {
                anchors.centerIn: parent
                height: 50
                width: 58

                Rectangle {
                    anchors.bottom: parent.bottom
                    color: "#3f5587"
                    height: 20
                    radius: 2
                    width: 10
                    x: 0
                }

                Rectangle {
                    anchors.bottom: parent.bottom
                    color: "#556da3"
                    height: 34
                    radius: 2
                    width: 10
                    x: 16
                }

                Rectangle {
                    anchors.bottom: parent.bottom
                    color: "#6781b8"
                    height: 26
                    radius: 2
                    width: 10
                    x: 32
                }

                Rectangle {
                    anchors.bottom: parent.bottom
                    color: "#8a9fcc"
                    height: 44
                    radius: 2
                    width: 10
                    x: 48
                }
            }
        }

        Text {
            Layout.alignment: Qt.AlignHCenter
            color: Colors.textPrimaryColor
            font.pixelSize: 22
            font.weight: Font.Medium
            text: "Выберите таблицу и направление/факультет"
        }

        Text {
            Layout.alignment: Qt.AlignHCenter
            color: Colors.textFaintColor
            font.pixelSize: 19
            text: "для начала работы со статистикой"
        }

        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredHeight: 1
            Layout.preferredWidth: 90
            Layout.topMargin: 10
            color: "transparent"

            gradient: Gradient {
                orientation: Gradient.Horizontal

                GradientStop {
                    color: "transparent"
                    position: 0.0
                }

                GradientStop {
                    color: Colors.accentColor
                    position: 0.5
                }

                GradientStop {
                    color: "transparent"
                    position: 1.0
                }
            }
        }

        Text {
            Layout.alignment: Qt.AlignHCenter
            Layout.topMargin: 4
            color: Colors.textFaintColor
            font.pixelSize: 16
            text: "Список доступных таблиц - слева"
        }
    }
}
