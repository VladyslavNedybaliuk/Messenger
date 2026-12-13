import QtQuick 2.15
import QtQuick.Controls
import QtQuick.Layouts
import Client.ContextModel 1.0

PageTemplate {
    id: root

    readonly property bool hasQuery: searchField.text.trim().length > 0

    footer: Footer {
        width: root.width
        height: Geometry.footer.height
    }

    Component.onCompleted: {
        searchField.forceActiveFocus()
        messageVM.clearSearch()
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: Geometry.searchPage.sideMargin
            Layout.rightMargin: Geometry.searchPage.sideMargin
            Layout.topMargin: Geometry.searchPage.topMargin
            spacing: Geometry.searchPage.spacing

            ToolButton {
                text: "←"
                font.pixelSize: Geometry.searchPage.backFontSize
                onClicked: appVM.setCurrentPage(
                               ContextModel.CHATS_PAGE)
            }

            Rectangle {
                Layout.fillWidth: true
                height: Geometry.searchPage.fieldHeight
                radius: height / 2
                color: Styles.secondaryBackground

                Text {
                    id: searchIcon
                    anchors.left: parent.left
                    anchors.leftMargin: Geometry.searchPage.iconLeftMargin
                    anchors.verticalCenter: parent.verticalCenter
                    text: "🔍"
                    font.pixelSize: Geometry.searchPage.fieldFontSize
                    color: Styles.secondaryTextColor
                }

                TextField {
                    id: searchField
                    anchors.left: searchIcon.right
                    anchors.leftMargin: Geometry.searchPage.textLeftMargin
                    anchors.right: clearButton.left
                    anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: Geometry.searchPage.fieldFontSize
                    color: Styles.baseTextColor
                    placeholderText: "Search"
                    placeholderTextColor: Styles.secondaryTextColor
                    clip: true
                    background: Item {}
                    onTextChanged: {
                        searchVM.search(text)
                        messageVM.searchMessages(text, -1)
                    }
                    Keys.onEscapePressed: appVM.setCurrentPage(
                                              ContextModel.CHAT_LIST_PAGE)
                }

                ToolButton {
                    id: clearButton
                    anchors.right: parent.right
                    anchors.rightMargin: Geometry.searchPage.clearRightMargin
                    anchors.verticalCenter: parent.verticalCenter
                    text: "✕"
                    font.pixelSize: Geometry.searchPage.fieldFontSize
                    onClicked: {
                        if (searchField.text.length > 0) {
                            searchField.clear()
                            searchField.forceActiveFocus()
                        } else {
                            appVM.setCurrentPage(ContextModel.CHAT_LIST_PAGE)
                        }
                    }
                }
            }
        }

        ListView {
            id: recentStrip
            Layout.fillWidth: true
            Layout.preferredHeight: Geometry.searchPage.recentHeight
            Layout.topMargin: Geometry.searchPage.topMargin
            visible: !root.hasQuery && count > 0
            orientation: ListView.Horizontal
            leftMargin: Geometry.searchPage.recentSideMargin
            rightMargin: Geometry.searchPage.recentSideMargin
            spacing: Geometry.searchPage.recentSpacing
            clip: true
            model: searchVM.recentResults

            delegate: Item {
                width: Geometry.searchPage.recentItemWidth
                height: recentStrip.height

                Column {
                    anchors.fill: parent
                    spacing: Geometry.searchPage.recentItemSpacing

                    Avatar {
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: Geometry.searchPage.recentAvatarSize
                        height: Geometry.searchPage.recentAvatarSize
                        name: model.name
                        source: model.avatarUrl
                    }
                    Text {
                        width: parent.width
                        horizontalAlignment: Text.AlignHCenter
                        text: model.name
                        elide: Text.ElideRight
                        font.pixelSize: Geometry.searchPage.recentNameFontSize
                        color: Styles.baseTextColor
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: root.openItem(model)
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.topMargin: Geometry.searchPage.topMargin
            height: Geometry.searchPage.sectionHeight
            color: Styles.secondaryBackground

            Text {
                anchors.left: parent.left
                anchors.leftMargin: Geometry.searchPage.sectionSidePadding
                anchors.verticalCenter: parent.verticalCenter
                text: root.hasQuery ? "Results" : "Recent"
                font.pixelSize: Geometry.searchPage.sectionFontSize
                font.weight: Font.Medium
                color: Styles.secondaryTextColor
            }

            Text {
                anchors.right: parent.right
                anchors.rightMargin: Geometry.searchPage.sectionSidePadding
                anchors.verticalCenter: parent.verticalCenter
                visible: !root.hasQuery && chatList.count > 0
                text: "Clear"
                font.pixelSize: Geometry.searchPage.sectionFontSize
                color: Styles.secondaryTextColor

                MouseArea {
                    anchors.fill: parent
                    anchors.margins: Geometry.searchPage.touchMargin
                    onClicked: searchVM.clearRecents()
                }
            }
        }

        ListView {
            id: chatList
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: root.hasQuery ? searchVM.searchReults : searchVM.recentResults

            delegate: Item {
                width: chatList.width
                height: Geometry.searchPage.rowHeight

                Row {
                    anchors.fill: parent
                    anchors.leftMargin: Geometry.searchPage.rowSideMargin
                    anchors.rightMargin: Geometry.searchPage.rowSideMargin
                    spacing: Geometry.searchPage.rowSpacing

                    Avatar {
                        anchors.verticalCenter: parent.verticalCenter
                        width: Geometry.searchPage.rowAvatarSize
                        height: Geometry.searchPage.rowAvatarSize
                        name: model.name
                        source: model.avatarUrl
                    }

                    Item {
                        width: parent.width - Geometry.searchPage.rowAvatarSize - Geometry.searchPage.rowSpacing
                        height: parent.height

                        Column {
                            anchors.verticalCenter: parent.verticalCenter
                            width: parent.width
                            spacing: Geometry.searchPage.rowTextSpacing
                            Text {
                                width: parent.width
                                text: model.name
                                elide: Text.ElideRight
                                font.pixelSize: Geometry.searchPage.rowNameFontSize
                                font.weight: Font.DemiBold
                                color: Styles.baseTextColor
                            }
                            Text {
                                width: parent.width
                                text: model.subtitle
                                elide: Text.ElideRight
                                font.pixelSize: Geometry.searchPage.rowSubtitleFontSize
                                color: Styles.secondaryTextColor
                            }
                        }

                        Rectangle {
                            anchors.bottom: parent.bottom
                            width: parent.width
                            height: Geometry.searchPage.separatorHeight
                            color: Styles.borderColor
                            opacity: Geometry.searchPage.separatorOpacity
                        }
                    }
                }

                MouseArea {
                    anchors.fill: parent
                    onClicked: root.openItem(model)
                }
            }

            footer: Column {
                width: chatList.width
                visible: root.hasQuery && messageVM.searchResults.count > 0
                height: visible ? implicitHeight : 0

                Rectangle {
                    width: parent.width
                    height: Geometry.searchPage.sectionHeight
                    color: Styles.secondaryBackground

                    Row {
                        anchors.left: parent.left
                        anchors.leftMargin: Geometry.searchPage.sectionSidePadding
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: Geometry.searchPage.countBadgeSpacing

                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Messages"
                            font.pixelSize: Geometry.searchPage.sectionFontSize
                            font.weight: Font.Medium
                            color: Styles.secondaryTextColor
                        }

                        Rectangle {
                            anchors.verticalCenter: parent.verticalCenter
                            width: countText.implicitWidth + Geometry.searchPage.countBadgeHPadding * 2
                            height: countText.implicitHeight + Geometry.searchPage.countBadgeVPadding * 2
                            radius: height / 2
                            color: Styles.primaryColor

                            Text {
                                id: countText
                                anchors.centerIn: parent
                                text: messageVM.searchResults.count
                                font.pixelSize: Geometry.searchPage.countBadgeFontSize
                                font.weight: Font.DemiBold
                                color: Styles.onPrimaryTextColor
                            }
                        }
                    }
                }

                Repeater {
                    model: messageVM.searchResults

                    delegate: Rectangle {
                        width: chatList.width
                        height: Geometry.searchPage.messageRowHeight
                        color: messageArea.containsMouse ? Styles.pressedBackground : "transparent"

                        Row {
                            anchors.fill: parent
                            anchors.leftMargin: Geometry.searchPage.rowSideMargin
                            anchors.rightMargin: Geometry.searchPage.rowSideMargin
                            spacing: Geometry.searchPage.rowSpacing

                            Avatar {
                                anchors.verticalCenter: parent.verticalCenter
                                width: Geometry.searchPage.messageAvatarSize
                                height: Geometry.searchPage.messageAvatarSize
                                name: model.chatName
                                source: model.avatarUrl
                            }

                            Column {
                                anchors.verticalCenter: parent.verticalCenter
                                width: parent.width - Geometry.searchPage.messageAvatarSize - Geometry.searchPage.rowSpacing
                                spacing: Geometry.searchPage.messageRowSpacing

                                Item {
                                    width: parent.width
                                    height: nameLabel.implicitHeight

                                    Text {
                                        id: nameLabel
                                        anchors.left: parent.left
                                        anchors.right: timeLabel.left
                                        anchors.rightMargin: Geometry.searchPage.rowSpacing
                                        text: model.chatName
                                        elide: Text.ElideRight
                                        font.pixelSize: Geometry.searchPage.rowNameFontSize
                                        font.weight: Font.DemiBold
                                        color: Styles.baseTextColor
                                    }

                                    Text {
                                        id: timeLabel
                                        anchors.right: parent.right
                                        anchors.verticalCenter: nameLabel.verticalCenter
                                        text: model.time
                                        font.pixelSize: Geometry.searchPage.messageTimeFontSize
                                        color: Styles.secondaryTextColor
                                    }
                                }

                                HighlightedText {
                                    width: parent.width
                                    prefix: model.isOwn ? "You:" : model.sender + ":"
                                    snippet: model.snippet
                                    font.pixelSize: Geometry.searchPage.messageTextFontSize
                                    color: Styles.baseTextColor
                                }
                            }
                        }

                        Rectangle {
                            anchors.bottom: parent.bottom
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.leftMargin: Geometry.searchPage.rowSideMargin + Geometry.searchPage.messageAvatarSize + Geometry.searchPage.rowSpacing
                            height: Geometry.searchPage.separatorHeight
                            color: Styles.borderColor
                            opacity: Geometry.searchPage.separatorOpacity
                        }

                        MouseArea {
                            id: messageArea
                            anchors.fill: parent
                            hoverEnabled: true
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                messageVM.jumpToMessage(model.chatId, model.messageId)
                                appVM.setCurrentPage(ContextModel.CHAT_PAGE)
                            }
                        }
                    }
                }
            }

            Column {
                anchors.centerIn: parent
                spacing: Geometry.searchPage.emptySpacing
                visible: chatList.count === 0 && !(root.hasQuery && messageVM.searchResults.count > 0)

                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: root.hasQuery ? "🔍" : "💬"
                    font.pixelSize: Geometry.searchPage.emptyIconFontSize
                    opacity: Geometry.searchPage.emptyIconOpacity
                }
                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    text: root.hasQuery ? "Nothing found" : "No recent searches"
                    font.pixelSize: Geometry.searchPage.emptyFontSize
                    color: Styles.secondaryTextColor
                }
            }
        }
    }

    function openItem(item) {
        if (item.isChat)
            searchVM.openChatById(item.id)
        else
            searchVM.openChatByUser(item.id)
        appVM.setCurrentPage(ContextModel.CHAT_PAGE)
    }
}
