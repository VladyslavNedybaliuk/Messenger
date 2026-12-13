import QtQuick

Rectangle {
    id: ab
    property string icon: ""
    property string label: ""
    signal clicked

    height: root.Geometry.profile.actionHeight
    radius: root.Geometry.profile.actionRadius
    color: !enabled ? Styles.secondaryBackground : (area.pressed ? Styles.pressedBackground : Styles.secondaryBackground)
    opacity: enabled ? 1.0 : 0.6
    scale: area.pressed ? root.Geometry.profile.pressedScale : 1.0
    Behavior on scale {
        NumberAnimation {
            duration: root.Geometry.profile.pressAnimationDuration
        }
    }

    Column {
        anchors.centerIn: parent
        spacing: 4

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: ab.icon
            font.pixelSize: root.Geometry.profile.actionIconFontSize
            color: Styles.primaryColor
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: ab.label
            font.pixelSize: root.Geometry.profile.actionFontSize
            font.weight: Font.Medium
            color: Styles.baseTextColor
        }
    }

    MouseArea {
        id: area
        anchors.fill: parent
        enabled: ab.enabled
        cursorShape: Qt.PointingHandCursor
        onClicked: ab.clicked()
    }
}
