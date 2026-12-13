import QtQuick

Item {
    id: header
    property alias title: titleText.text

    width: parent ? parent.width : implicitWidth
    height: Geometry.chatList.header.height

    Rectangle {
        anchors.fill: parent
        color: Styles.background
    }

    Text {
        id: titleText
        anchors.left: parent.left
        anchors.leftMargin: Geometry.chatList.header.sidePadding
        anchors.verticalCenter: parent.verticalCenter
        font.pixelSize: Geometry.chatList.header.fontSize
        font.weight: Font.DemiBold
        color: Styles.baseTextColor
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: Geometry.chatList.borderWidth
        color: Styles.borderColor
    }
}
