import QtQuick 2.15

import Client.ContextModel 1.0

Item {
    property alias name: headerPageName.text

    id: header
    width: parent.width
    height: root.Geometry.profile.headerHeight
    anchors.topMargin: root.Geometry.profile.topMargin

    Text {
        id: headerPageName
        anchors.left: parent.left
        anchors.leftMargin: root.Geometry.profile.headerSidePadding
        anchors.verticalCenter: parent.verticalCenter
        font.pixelSize: root.Geometry.profile.headerFontSize
        font.weight: Font.DemiBold
        color: Styles.baseTextColor
    }

    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: root.Geometry.profile.borderWidth
        color: Styles.borderColor
    }
}
