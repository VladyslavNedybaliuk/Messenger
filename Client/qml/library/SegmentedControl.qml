import QtQuick

Row {
    id: control

    property var model: []
    property int currentIndex: 0

    signal activated(int index)

    spacing: Geometry.settingsPage.segmentSpacing

    Repeater {
        model: control.model

        delegate: Rectangle {
            readonly property bool selected: control.currentIndex === index

            width: (control.width - (control.model.length - 1) * control.spacing) / control.model.length
            height: Geometry.settingsPage.segmentHeight
            radius: Geometry.settingsPage.segmentRadius
            color: selected ? Styles.primaryColor : Styles.chat.composerField

            Text {
                anchors.centerIn: parent
                text: modelData
                font.pixelSize: Geometry.settingsPage.segmentFontSize
                font.weight: selected ? Font.DemiBold : Font.Normal
                color: selected ? Styles.onPrimaryTextColor : Styles.baseTextColor
            }

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: control.activated(index)
            }
        }
    }
}
