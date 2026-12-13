import QtQuick 2.15

import Client.ContextModel 1.0

Rectangle {
    id: bottomNav
    width: parent.width
    height: Geometry.footer.contentHeight + safeAreaBottom
    anchors.bottom: parent.bottom
    color: Styles.background

    Rectangle {
        width: parent.width
        height: Geometry.footer.borderWidth
        color: Styles.borderColor
    }

    property int safeAreaBottom: 0

    Row {
        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        width: parent.width
        height: Geometry.footer.contentHeight

        Repeater {
            model: [{
                    "icon": "💬",
                    "label": "Chats",
                    "page": ContextModel.CHATS_PAGE
                }, {
                    "icon": "⚙️",
                    "label": "Settings",
                    "page": ContextModel.SETTINGS_PAGE
                }, {
                    "icon": "👤",
                    "label": "Profile",
                    "page": ContextModel.PROFILE_PAGE
                }]

            delegate: Item {
                width: bottomNav.width / 3
                height: Geometry.footer.contentHeight

                property bool isActive: appVM.currentPage === modelData.page

                Column {
                    anchors.centerIn: parent
                    spacing: Geometry.footer.itemSpacing

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: modelData.icon
                        font.pixelSize: Geometry.footer.iconFontSize
                        opacity: isActive ? 1.0 : Geometry.footer.inactiveOpacity
                    }

                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: modelData.label
                        font.pixelSize: Geometry.footer.labelFontSize
                        font.weight: isActive ? Font.DemiBold : Font.Normal
                        color: isActive ? Styles.inputField.colorPrimary : Styles.secondaryTextColor
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: appVM.setCurrentPage(modelData.page)
                }
            }
        }
    }
}
