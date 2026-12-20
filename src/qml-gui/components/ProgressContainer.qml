import QtQuick
import QtQuick.Layouts

Item {
    id: root

    // Входные данные прогресса
    property real progress: 0.0
    property bool active: false
    property string processName: ""
    property string processMessage: ""

    // Настройки внешнего вида и поведения
    property color textColor: "#9CA3AF"
    property color trackColor: "#2A2A2A"
    property color fillColor: "#3B82F6"
    property color shimmerColor: Qt.rgba(1, 1, 1, 0.35)
    property int fontSize: 11
    property real barWidth: 300
    property real barHeight: height / 3.8
    property int hideDelay: 1400
    property int fadeDuration: 250
    property int fillDuration: 250

    // Чтобы контейнер автоматически подстраивался под содержимое
    implicitWidth: contentRow.implicitWidth
    implicitHeight: contentRow.implicitHeight

    property bool _displayActive: root.active

    onActiveChanged: {
        if (root.active) {
            hideDelayTimer.stop()
            root._displayActive = true
        } else {
            hideDelayTimer.restart()
        }
    }

    Timer {
        id: hideDelayTimer
        interval: root.hideDelay
        repeat: false
        onTriggered: root._displayActive = false
    }

    opacity: root._displayActive ? 1.0 : 0.0
    visible: opacity > 0.0
    Behavior on opacity {
        NumberAnimation {
            duration: root.fadeDuration
            easing.type: Easing.InOutQuad
        }
    }

    RowLayout {
        id: contentRow
        anchors.fill: parent
        spacing: 15

        Text {
            Layout.alignment: Qt.AlignVCenter
            Layout.maximumWidth: root.barWidth * 1.2
            elide: Text.ElideRight
            color: root.textColor
            font.pointSize: root.fontSize
            text: root.processName
            visible: text !== ""
        }

        Rectangle {
            id: progressTrack
            Layout.alignment: Qt.AlignVCenter
            Layout.preferredWidth: root.barWidth
            Layout.minimumWidth: root.barWidth
            Layout.maximumWidth: root.barWidth
            Layout.preferredHeight: root.barHeight
            color: root.trackColor
            radius: height / 2
            clip: true

            Rectangle {
                id: progressFill
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.top: parent.top
                color: root.fillColor
                radius: height / 2
                clip: true
                width: parent.width * Math.max(0.0, Math.min(1.0, root.progress))

                Behavior on width {
                    NumberAnimation {
                        duration: root.fillDuration
                        easing.type: Easing.OutCubic
                    }
                }

                Rectangle {
                    id: shimmer
                    width: Math.max(progressTrack.width * 0.35, 40)
                    height: parent.height
                    y: 0
                    x: -width

                    gradient: Gradient {
                        orientation: Gradient.Horizontal
                        GradientStop {
                            position: 0.0; color: "transparent"
                        }
                        GradientStop {
                            position: 0.5; color: root.shimmerColor
                        }
                        GradientStop {
                            position: 1.0; color: "transparent"
                        }
                    }

                    SequentialAnimation on x {
                        running: root._displayActive && progressFill.width > 0
                        loops: Animation.Infinite

                        NumberAnimation {
                            from: -shimmer.width
                            to: progressTrack.width
                            duration: 2000
                            easing.type: Easing.InOutSine
                        }
                        PauseAnimation {
                            duration: 400
                        }
                    }
                }
            }
        }

        Text {
            Layout.alignment: Qt.AlignVCenter
            Layout.maximumWidth: root.barWidth * 1.2
            elide: Text.ElideRight
            color: root.textColor
            font.pointSize: root.fontSize
            text: root.processMessage
            visible: text !== ""
        }
    }
}
