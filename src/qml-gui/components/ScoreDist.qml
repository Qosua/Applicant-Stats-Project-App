import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtGraphs

Rectangle {
    id: root

    property int bucketStep: 10
    property var distribution: []
    property int firstBucketScore: 100
    readonly property int maxValue: {
        let m = 0;
        for (let i = 0; i < distribution.length; ++i)
            if (distribution[i] > m)
                m = distribution[i];
        return Math.max(m, 1);
    }

    border.color: Colors.borderColor
    border.width: 1
    color: Colors.cardColor
    radius: 12

    ColumnLayout {
        anchors.fill: parent
        anchors.leftMargin: 0
        anchors.margins: 6
        spacing: 2

        Label {
            Layout.fillWidth: true
            color: Colors.textPrimaryColor
            elide: Text.ElideRight
            font.pixelSize: 16
            horizontalAlignment: Qt.AlignHCenter
            text: "Распределение баллов поступающих"
        }

        GraphsView {
            id: graph

            Layout.fillHeight: true
            Layout.fillWidth: true

            axisX: BarCategoryAxis {
                categories: {
                    let cats = [];
                    for (let i = 0; i < root.distribution.length; ++i)
                        if (i % 2 === 0)
                            cats.push(String(root.firstBucketScore + i * root.bucketStep));

                    return cats;
                }
                titleColor: Colors.textSecondaryColor
                titleFont.pixelSize: 14
                titleText: "Диапозоны баллов"
                titleVisible: true
            }
            axisY: ValueAxis {
                labelFormat: "%.0f"
                max: Math.ceil(root.maxValue * 1.1 / 2) * 2
                min: 0
                subTickCount: 1
                tickInterval: 1
                titleColor: Colors.textSecondaryColor
                titleFont.pixelSize: 14
                titleText: "Количество абитуриентов"
                titleVisible: true
            }
            theme: GraphsTheme {
                axisX.mainColor: "transparent"
                axisX.subColor: "transparent"
                axisY.mainColor: "transparent"
                axisY.subColor: "transparent"
                backgroundColor: "transparent"
                borderColors: [Colors.successColor]
                colorScheme: GraphsTheme.ColorScheme.Dark
                grid.mainColor: Colors.chartGridMainColor
                grid.mainWidth: 1
                grid.subColor: Colors.chartGridSubColor
                grid.subWidth: 1
                labelFont.pixelSize: 13
                labelTextColor: Colors.textSecondaryColor
                plotAreaBackgroundColor: Colors.chartPlotColor
                seriesColors: [Colors.successColor]
            }

            BarSeries {
                barWidth: 0.9
                labelsMargin: 4

                BarSet {
                    values: root.distribution
                }
            }
        }
    }
}
