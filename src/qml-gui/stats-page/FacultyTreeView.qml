import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

TreeView {
    id: treeView

    model: treeViewModel
    clip: true

    signal directionSelected(int sourceIndex)
    signal facultySelected(string facultyName)
    signal selectionCleared()

    selectionModel: ItemSelectionModel {
    }

    NumberAnimation {
        id: scrollAnim
        target: treeView
        property: "contentY"
        duration: 180
        easing.type: Easing.OutQuad
    }
    WheelHandler {
        onWheel: (event) => {
            const delta = event.angleDelta.y * 0.54
            const animY = scrollAnim.running
                ? scrollAnim.to
                : treeView.contentY

            scrollAnim.to = Math.max(0, Math.min(animY - delta, treeView.contentHeight - treeView.height))
            scrollAnim.restart()
        }
    }


    rowSpacing: 3
    boundsBehavior: Flickable.StopAtBounds

    delegate: TreeViewDelegate {
        id: treeDelegate

        onClicked: {
            if (model.isFaculty) {
                console.log("Faculty - " + model.display)
                treeView.facultySelected(model.display)

                statsPageModel.setLastChosenFacultyInfo(model.display);

            } else {
                console.log("Direction - " + model.display)
                treeView.directionSelected(model.sourceIndex)

                statsPageModel.setLastChosenDirectionInfo(model.code,
                                                          model.display,
                                                          model.studyType,
                                                          model.studyForm);
            }
        }

        HoverHandler {
            id: delegatHover
            cursorShape: Qt.PointingHandCursor
        }

        implicitWidth: treeView.width

        topPadding: 5
        bottomPadding: 5
        leftPadding: 15 + depth * 10
        implicitHeight: 25
        indentation: 20

        indicator: Item {
            width: 16
            height: 16

            anchors.verticalCenter: parent.verticalCenter
            anchors.margins: 1

            Label {
                anchors.verticalCenter: parent.verticalCenter
                text: treeDelegate.expanded ? "⯆" : "⯈"
                color: ThemeManager.accentMutedColor
                font.pixelSize: 14
            }
        }

        contentItem: RowLayout {
            spacing: 10

            Label {
                visible: !model.isFaculty
                text: model.code ?? "ОШИБКА КОДА НАПРАВЛЕНИЯ"
                elide: Text.ElideRight
                font.pixelSize: 14
                color: ThemeManager.textMutedColor
                verticalAlignment: Text.AlignVCenter
                Layout.fillHeight: true
            }
            Label {
                text: model.display
                elide: Text.ElideRight
                color: ThemeManager.textSecondaryColor
                font.pixelSize: model.isFaculty ? 16 : 14
                verticalAlignment: Text.AlignVCenter
                Layout.fillHeight: true
            }
            Label {
                visible: (!model.isFaculty && model.studyForm !== "")
                text: model.studyForm ?? "ОШИБКА ФОРМЫ ОБУЧЕНИЯ"
                elide: Text.ElideRight
                font.pixelSize: 14
                color: ThemeManager.textInfoMutedColor
                verticalAlignment: Text.AlignVCenter
                Layout.fillHeight: true
            }
            Label {
                visible: !model.isFaculty
                text: model.studyType ?? "ОШИБКА ВИДА ОБУЧЕНИЯ"
                elide: Text.ElideRight
                font.pixelSize: 14
                color: ThemeManager.textSuccessMutedColor
                verticalAlignment: Text.AlignVCenter
                Layout.fillHeight: true
            }
            // Label {
            //     visible: !model.isFaculty
            //     text: (model.poolSize ?? 0) + " / " + (model.capacity ?? 0)
            //     font.pixelSize: 14
            //     color: {
            //         if (model.isFaculty)
            //             return "#888888"
            //         if (model.capacity === 0)
            //             return "#27ae60"
            //         let ratio = (model.poolSize ?? 0) / Math.max(model.capacity ?? 1, 1)
            //         return ratio >= 1.0 ? "#27ae60" : ratio >= 0.7 ? "#f39c12" : "#e74c3c"
            //     }
            //     verticalAlignment: Text.AlignVCenter
            //     Layout.fillHeight: true
            // }
            Item {
                Layout.fillWidth: true
            }
        }

        background: Rectangle {
            radius: 8
            implicitWidth: treeView.width

            Behavior on color {
                ColorAnimation {
                    duration: 100
                }
            }

            color: treeDelegate.current ? ThemeManager.surfaceSelectedColor
                : treeDelegate.hovered ? ThemeManager.surfaceHoverColor
                    : ThemeManager.panelColor
        }
    }
}

