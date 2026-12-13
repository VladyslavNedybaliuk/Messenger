import QtQuick

Item {
    id: root
    enabled: false

    property alias source: icon.source
    property alias text: textIcon.text
    property alias font: textIcon.font.pixelSize
    property alias textColor: textIcon.color
    property alias color: background.color
    property alias backgroundOpacity: background.opacity
    property alias radius: background.radius

    signal clicked

    Rectangle {
        id: background
        radius: width / 2
        anchors.fill: parent
    }

    Image {
        id: icon
        visible: source !== ""
        width: root.width / 2
        height: root.height / 2
        anchors.centerIn: parent
    }

    Text {
        id: textIcon
        visible: text !== ""
        anchors.fill: parent
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    MouseArea {
        id: mouseArea
        enabled: root.enabled
        anchors.fill: parent

        onClicked: root.clicked()
    }
}
