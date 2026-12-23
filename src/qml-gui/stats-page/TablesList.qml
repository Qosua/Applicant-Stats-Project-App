import QtQuick
import QtQuick.Layouts
import QtGraphs
import QtQuick.Controls
import ApplicantStatsProjectModule

Rectangle {
    id: tablesList

    property bool collapsed: false
    readonly property int collapsedHeight: buttonsBar.height + 1
    property bool dropped: dropArea.containsDrag

    DropArea {
        id: dropArea

        anchors.fill: parent
        keys: ["text/uri-list"]

        onDropped: drop => {
            if (drop.hasUrls) {
                for (let i = 0; i < drop.urls.length; i++) {
                    let path = drop.urls[i].toString();
                    path = path.replace(/^file:\/\/\//, "");

                    qmlHelper.addNewTable(path);
                }
            }
        }
        onEntered: drag => {
            drag.accept(Qt.CopyAction);
        }
    }

    Rectangle {
        id: buttonsBar

        property bool sortFlag: false

        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        color: "transparent"
        height: 38

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 10
            anchors.margins: 3
            anchors.rightMargin: 10
            spacing: 7

            PageButton {
                Layout.preferredHeight: parent.height
                Layout.preferredWidth: parent.height + 7
                btnIconColor: ThemeManager.iconColor
                btnIconSource: !tablesList.collapsed ? "qrc:/resources/icons/angle-down.png" : "qrc:/resources/icons/angle-up.png"
                btnToolTipDelay: 700
                btnToolTipName: tablesList.collapsed ? " Развернуть " : " Свернуть "
                iconSize: 20

                onClicked: {
                    tablesList.collapsed = !tablesList.collapsed;
                }
            }

            Item {
                Layout.fillHeight: true
                Layout.fillWidth: true

                MouseArea {
                    anchors.fill: parent

                    onDoubleClicked: {
                        tablesList.collapsed = !tablesList.collapsed;
                    }
                }
            }

            PageButton {
                Layout.preferredHeight: parent.height
                Layout.preferredWidth: parent.height + 7
                btnIconColor: ThemeManager.iconColor
                btnIconSource: "qrc:/resources/icons/plus.png"
                btnToolTipDelay: 700
                btnToolTipName: " Добавить таблицу "
                iconSize: 20

                onClicked: {
                    qmlHelper.addNewTableFromExploler();
                }
            }

            PageButton {
                Layout.preferredHeight: parent.height
                Layout.preferredWidth: parent.height + 7
                btnIconColor: ThemeManager.iconColor
                btnIconSource: "qrc:/resources/icons/folder.png"
                btnToolTipDelay: 700
                btnToolTipName: " Открыть папку хранения таблиц "
                iconSize: 20

                onClicked: {
                    qmlHelper.openAppCacheFolder();
                    console.log("asdasdasd");
                }
            }

            PageButton {
                property bool sortFlag: true

                Layout.preferredHeight: parent.height
                Layout.preferredWidth: parent.height + 7
                btnIconColor: ThemeManager.iconColor
                btnIconSource: "qrc:/resources/icons/sort-alpha-down.png"
                btnToolTipDelay: 700
                btnToolTipName: " Сортировать по имени "
                iconSize: 20

                onClicked: {
                    if (sortFlag) {
                        sortFilterProxyModel.sort(0, Qt.DescendingOrder);
                        sortFlag = false;
                    } else {
                        sortFilterProxyModel.sort(0, Qt.AscendingOrder);
                        sortFlag = true;
                    }
                }
            }
        }
    }

    Rectangle {
        id: someKindOfBorder

        anchors.left: parent.left
        anchors.leftMargin: 1
        anchors.right: parent.right
        anchors.rightMargin: 1
        anchors.top: buttonsBar.bottom
        color: ThemeManager.borderColor
        height: 1
        visible: !tablesList.collapsed
    }

    Rectangle {
        id: viewRect

        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.margins: 10
        anchors.right: parent.right
        anchors.top: someKindOfBorder.bottom
        color: "transparent"
        visible: !tablesList.collapsed

        ListView {
            id: listView

            anchors.fill: parent
            anchors.margins: 4
            boundsBehavior: Flickable.StopAtBounds
            clip: true
            model: sortFilterProxyModel
            spacing: 5

            delegate: Rectangle {
                id: delegat

                readonly property bool selected: qmlHelper.currentTablePath === tableFullPath

                color: {
                    if (selected)
                        return ThemeManager.surfaceSelectedColor;
                    if (delegatHover.hovered)
                        return ThemeManager.surfaceHoverColor;
                    return ThemeManager.surfaceLightColor;
                }
                implicitHeight: 60
                implicitWidth: viewRect.width - 10
                radius: 10

                Behavior on color {
                    ColorAnimation {
                        duration: 100
                    }
                }

                MouseArea {
                    anchors.fill: parent

                    onClicked: {
                        qmlHelper.currentTablePath = tableFullPath;
                        qmlHelper.sendSignalToProceedTable(tableName, customComboBox.currentValue);
                    }

                    HoverHandler {
                        id: delegatHover

                        cursorShape: Qt.PointingHandCursor
                    }
                }

                Image {
                    id: icon

                    anchors.left: parent.left
                    anchors.leftMargin: 8
                    anchors.margins: 5
                    anchors.top: parent.top
                    height: 20
                    source: model.tableIconPath
                    width: 20
                }

                Text {
                    id: tableLastChangeDateText

                    anchors.left: icon.right
                    anchors.margins: 5
                    anchors.top: parent.top
                    color: ThemeManager.textMutedColor
                    elide: Text.ElideRight
                    font.pointSize: 11
                    text: "(" + model.tableLastChangeDate + ")"
                }

                Text {
                    id: tableNameText

                    anchors.left: tableLastChangeDateText.right
                    anchors.margins: 5
                    anchors.right: updateButton.left
                    anchors.top: parent.top
                    color: ThemeManager.textPrimaryColor
                    elide: Text.ElideRight
                    font.pointSize: 11
                    text: model.tableName
                }

                CustomComboBox {
                    id: customComboBox

                    anchors.left: parent.left
                    anchors.margins: 5
                    anchors.right: updateButton.left
                    anchors.top: icon.bottom
                    comboBoxModel: entryCommisionsListModel
                    implicitHeight: 27

                    Component.onCompleted: {
                        currentIndex = (entryCommisionId ? (entryCommisionId != -1 ? entryCommisionId : 0) : 0);
                    }
                    onCurrentIndexChanged: {
                        tablesListModel.setNewCurrentIndex(indexInArray, currentIndex);
                    }
                }

                PageButton {
                    id: updateButton

                    anchors.bottom: parent.bottom
                    anchors.margins: 10
                    anchors.right: parent.right
                    anchors.top: parent.top
                    btnIconColor: ThemeManager.iconColor
                    btnIconSource: "qrc:/resources/icons/update-60.png"
                    btnToolTipDelay: 700
                    btnToolTipName: "обновить"
                    iconSize: 24
                    implicitWidth: parent.height - 20

                    onClicked: {
                        qmlHelper.currentTablePath = tableFullPath;
                        qmlHelper.sendSignalToProceedTable(tableName, customComboBox.currentValue);
                    }
                }
            }
        }
    }

    Item {
        id: emptyPlaceholder

        anchors.fill: parent
        visible: listView.count === 0

        ColumnLayout {
            anchors.centerIn: parent
            spacing: 10

            PageButton {
                id: placeHolderBtn

                Layout.alignment: Qt.AlignHCenter
                Layout.preferredHeight: 38
                Layout.preferredWidth: 38
                btnIconColor: ThemeManager.iconColor
                btnIconSource: "qrc:/resources/icons/plus.png"
                btnToolTipDelay: 700
                iconSize: 38
                opacity: tablesList.dropped ? 1.0 : 0.6

                Behavior on opacity {
                    NumberAnimation {
                        duration: 120
                    }
                }

                onClicked: {
                    qmlHelper.addNewTableFromExploler();
                }
            }

            Text {
                Layout.alignment: Qt.AlignHCenter
                color: tablesList.dropped ? ThemeManager.iconColor : ThemeManager.textFaintColor
                font.pointSize: 14
                horizontalAlignment: Text.AlignHCenter
                lineHeight: 1.2
                text: tablesList.dropped ? "Отпустите, чтобы добавить" : "Перетащите таблицу сюда\nили нажмите +"
            }
        }
    }
}
