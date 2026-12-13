import QtQuick 2.15
import QtQuick.Controls

PageTemplate {
    id: root

    background: Rectangle {
        color: Styles.groupedBackground
    }

    footer: Footer {
        width: root.width
        height: Geometry.footer.height
    }

    readonly property var textSizes: ["Small", "Medium", "Large"]
    readonly property var themes: ["Light", "Dark"]

    PageHeader {
        id: header
        anchors.top: parent.top
        title: "Settings"
    }

    Flickable {
        id: flick
        anchors.top: header.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        contentWidth: width
        contentHeight: content.height + Geometry.settingsPage.bottomPadding
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: content
            y: Geometry.settingsPage.sectionSpacing
            x: Geometry.settingsPage.sideMargin
            width: flick.width - 2 * Geometry.settingsPage.sideMargin
            spacing: Geometry.settingsPage.sectionSpacing

            Rectangle {
                width: parent.width
                height: Geometry.settingsPage.profileRowHeight
                radius: Geometry.settingsPage.cardRadius
                color: Styles.basePanelColor

                Row {
                    anchors.fill: parent
                    anchors.leftMargin: Geometry.settingsPage.sideMargin
                    anchors.rightMargin: Geometry.settingsPage.sideMargin
                    spacing: Geometry.settingsPage.rowSpacing

                    Avatar {
                        anchors.verticalCenter: parent.verticalCenter
                        width: Geometry.settingsPage.avatarSize
                        height: Geometry.settingsPage.avatarSize
                        name: sessionVM.profile.name
                        source: sessionVM.profile.avatarUrl ? sessionVM.profile.avatarUrl : ""
                    }

                    Column {
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: Geometry.settingsPage.textSpacing

                        Text {
                            text: sessionVM.profile.name
                            font.pixelSize: Geometry.settingsPage.nameFontSize
                            font.weight: Font.DemiBold
                            color: Styles.baseTextColor
                        }
                        Text {
                            text: sessionVM.profile.login
                            font.pixelSize: Geometry.settingsPage.loginFontSize
                            color: Styles.secondaryTextColor
                        }
                    }
                }
            }

            Text {
                leftPadding: Geometry.settingsPage.sectionLabelSideMargin
                text: "APPEARANCE"
                font.pixelSize: Geometry.settingsPage.sectionLabelFontSize
                font.weight: Font.DemiBold
                color: Styles.secondaryTextColor
            }

            Rectangle {
                width: parent.width
                height: appearance.height + 2 * Geometry.settingsPage.cardPadding
                radius: Geometry.settingsPage.cardRadius
                color: Styles.basePanelColor

                Column {
                    id: appearance
                    x: Geometry.settingsPage.cardPadding
                    y: Geometry.settingsPage.cardPadding
                    width: parent.width - 2 * Geometry.settingsPage.cardPadding
                    spacing: Geometry.settingsPage.cardSpacing

                    Text {
                        text: "Text size"
                        font.pixelSize: Geometry.settingsPage.rowFontSize
                        color: Styles.baseTextColor
                    }

                    SegmentedControl {
                        width: parent.width
                        model: root.textSizes
                        currentIndex: settingsVM.textSize
                        onActivated: function(index) { settingsVM.textSize = index }
                    }

                    Text {
                        text: "Theme"
                        font.pixelSize: Geometry.settingsPage.rowFontSize
                        color: Styles.baseTextColor
                    }

                    SegmentedControl {
                        width: parent.width
                        model: root.themes
                        currentIndex: settingsVM.darkTheme ? 1 : 0
                        onActivated: function(index) { settingsVM.darkTheme = index === 1 }
                    }
                }
            }

            Text {
                leftPadding: Geometry.settingsPage.sectionLabelSideMargin
                text: "NOTIFICATIONS"
                font.pixelSize: Geometry.settingsPage.sectionLabelFontSize
                font.weight: Font.DemiBold
                color: Styles.secondaryTextColor
            }

            Rectangle {
                width: parent.width
                height: Geometry.settingsPage.segmentHeight + 2 * Geometry.settingsPage.cardPadding
                radius: Geometry.settingsPage.cardRadius
                color: Styles.basePanelColor

                Item {
                    x: Geometry.settingsPage.cardPadding
                    y: Geometry.settingsPage.cardPadding
                    width: parent.width - 2 * Geometry.settingsPage.cardPadding
                    height: Geometry.settingsPage.segmentHeight

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: "Notify about new messages"
                        font.pixelSize: Geometry.settingsPage.rowFontSize
                        color: Styles.baseTextColor
                    }

                    Switch {
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        checked: settingsVM.notificationsEnabled
                        onToggled: settingsVM.notificationsEnabled = checked
                    }
                }
            }

            Rectangle {
                width: parent.width
                height: Geometry.settingsPage.actionRowHeight
                radius: Geometry.settingsPage.cardRadius
                color: logoutArea.pressed ? Styles.pressedBackground : Styles.basePanelColor

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: Geometry.settingsPage.sideMargin
                    text: "Log out"
                    font.pixelSize: Geometry.settingsPage.actionFontSize
                    color: Styles.dangerColor
                }

                MouseArea {
                    id: logoutArea
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: sessionVM.logout()
                }
            }
        }
    }
}
