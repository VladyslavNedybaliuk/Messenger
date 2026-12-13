import QtQuick 2.15
import QtQuick.Controls
import Client.ContextModel 1.0

PageTemplate {
    id: root

    readonly property QtObject geometry: Geometry.chatList

    footer: Footer {
        width: root.width
        height: Geometry.footer.height
    }

    function initials(name) {
        var parts = String(name).split(" ").filter(function (p) {
            return p.length > 0
        })
        return parts.map(function (p) {
            return p[0]
        }).join("").slice(0, 2).toUpperCase()
    }

    function avatarColor(id) {
        var s = String(id)
        var h = 0
        for (var i = 0; i < s.length; i++)
            h = (h * 31 + s.charCodeAt(i)) % 100000
        return Styles.avatarPalette[h % Styles.avatarPalette.length]
    }

    function formatChatTime(value) {
        if (value === undefined || value === null || value === "")
            return ""
        var d = new Date(value)
        if (isNaN(d.getTime()))
            return ""
        var now = new Date()
        if (d.toDateString() === now.toDateString())
            return Qt.formatTime(d, "hh:mm")
        var diff = (now.getTime() - d.getTime()) / 86400000
        if (diff < 7)
            return Qt.formatDate(d, "ddd")
        return Qt.formatDate(d, "MMM d")
    }

    Item {
        id: header
        width: parent.width
        height: root.geometry.header.height
        anchors.top: parent.top
        anchors.topMargin: root.geometry.topMargin

        Text {
            anchors.left: parent.left
            anchors.leftMargin: root.geometry.header.sidePadding
            anchors.verticalCenter: parent.verticalCenter
            text: "Chats"
            font.pixelSize: root.geometry.header.fontSize
            font.weight: Font.DemiBold
            color: Styles.baseTextColor
        }

        Row {
            anchors.right: parent.right
            anchors.rightMargin: root.geometry.header.sidePadding
            anchors.verticalCenter: parent.verticalCenter
            spacing: root.geometry.header.buttonSpacing

            Rectangle {
                width: root.geometry.header.buttonSize
                height: root.geometry.header.buttonSize
                radius: root.geometry.header.buttonRadius
                color: newChatArea.pressed ? Styles.pressedBackground : "transparent"
                scale: newChatArea.pressed ? root.geometry.pressedScale : 1.0
                Behavior on scale {
                    NumberAnimation {
                        duration: root.geometry.pressAnimationDuration
                    }
                }

                Text {
                    anchors.centerIn: parent
                    text: "\u270F\uFE0F"
                    font.pixelSize: root.geometry.header.newChatIconFontSize
                    color: Styles.primaryColor
                }

                MouseArea {
                    id: newChatArea
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        newChatDialog.text = ""
                        newChatDialog.open()
                    }
                }
            }

            Rectangle {
                width: root.geometry.header.buttonSize
                height: root.geometry.header.buttonSize
                radius: root.geometry.header.buttonRadius
                color: Styles.secondaryBackground
                scale: logoutArea.pressed ? root.geometry.pressedScale : 1.0
                Behavior on scale {
                    NumberAnimation {
                        duration: root.geometry.pressAnimationDuration
                    }
                }

                Text {
                    anchors.centerIn: parent
                    text: "↪"
                    font.pixelSize: root.geometry.header.logoutIconFontSize
                    color: Styles.baseTextColor
                }

                MouseArea {
                    id: logoutArea
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: sessionVM.logout()
                }
            }
        }

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: root.geometry.borderWidth
            color: Styles.borderColor
        }
    }

    Rectangle {
        id: searchBar
        width: parent.width - 2 * root.geometry.search.sideMargin
        height: root.geometry.search.height
        anchors.top: header.bottom
        anchors.topMargin: root.geometry.search.topMargin
        anchors.horizontalCenter: parent.horizontalCenter
        radius: root.geometry.search.radius
        color: Styles.secondaryBackground

        Text {
            id: searchIcon
            anchors.left: parent.left
            anchors.leftMargin: root.geometry.search.iconLeftMargin
            anchors.verticalCenter: parent.verticalCenter
            text: "🔍"
            font.pixelSize: root.geometry.search.iconFontSize
            opacity: root.geometry.search.iconOpacity
        }

        Text {
            anchors.left: searchIcon.right
            anchors.leftMargin: root.geometry.search.textLeftMargin
            anchors.right: parent.right
            anchors.rightMargin: root.geometry.search.textRightMargin
            anchors.verticalCenter: parent.verticalCenter
            font.pixelSize: root.geometry.search.fontSize
            color: Styles.secondaryTextColor
            elide: Text.ElideRight
            text: "Search"
        }

        MouseArea {
            anchors.fill: parent
            onClicked: appVM.setCurrentPage(ContextModel.SEARCH_PAGE)
        }
    }

    ListView {
        id: chatList
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.leftMargin: root.geometry.list.sideMargin
        anchors.rightMargin: root.geometry.list.sideMargin
        anchors.top: searchBar.bottom
        anchors.topMargin: root.geometry.list.topMargin
        anchors.bottom: parent.bottom
        clip: true
        spacing: 0

        model: chatVM.chats

        delegate: Item {
            id: del
            width: chatList.width
            height: root.geometry.item.height

            Rectangle {
                anchors.fill: parent
                color: rowArea.pressed ? Styles.pressedBackground : "transparent"
            }

            Avatar {
                id: avatar
                x: root.geometry.item.paddings
                anchors.verticalCenter: parent.verticalCenter

                width: root.geometry.item.avatarSize
                height: width

                name: model.name
                source: model.avatarUrl
                online: model.online
            }

            Row {
                id: meta
                anchors.right: parent.right
                anchors.rightMargin: root.geometry.item.paddings
                y: root.geometry.item.metaTopMargin
                spacing: root.geometry.item.metaSpacing

                Text {
                    visible: model.pinned === true
                    text: "📌"
                    font.pixelSize: root.geometry.item.pinFontSize
                    opacity: root.geometry.item.pinOpacity
                }
                Text {
                    visible: model.lastOwn === true
                    text: model.lastRead === true ? "\u2713\u2713" : "\u2713"
                    font.pixelSize: root.geometry.item.timeFontSize
                    color: model.lastRead === true ? Styles.chat.readStatus : Styles.secondaryTextColor
                }
                Text {
                    text: root.formatChatTime(model.updatedAt)
                    font.pixelSize: root.geometry.item.timeFontSize
                    color: Styles.secondaryTextColor
                }
            }

            Text {
                id: nameText
                anchors.left: avatar.right
                anchors.leftMargin: root.geometry.item.textLeftMargin
                anchors.right: meta.left
                anchors.rightMargin: root.geometry.item.nameRightMargin
                y: root.geometry.item.nameTopMargin
                text: name
                font.pixelSize: root.geometry.item.nameFontSize
                font.weight: Font.DemiBold
                color: Styles.baseTextColor
                elide: Text.ElideRight
            }

            Rectangle {
                id: unreadBadge
                visible: model.unread > 0
                anchors.right: parent.right
                anchors.rightMargin: root.geometry.item.paddings
                anchors.top: meta.bottom
                anchors.topMargin: root.geometry.item.badgeTopMargin
                height: root.geometry.item.badgeSize
                width: Math.max(height, badgeText.implicitWidth + 2 * root.geometry.item.badgeSidePadding)
                radius: height / 2
                color: Styles.primaryColor

                Text {
                    id: badgeText
                    anchors.centerIn: parent
                    text: model.unread > 99 ? "99+" : model.unread
                    font.pixelSize: root.geometry.item.badgeFontSize
                    font.weight: Font.DemiBold
                    color: Styles.onPrimaryTextColor
                }
            }

            Text {
                anchors.left: avatar.right
                anchors.leftMargin: root.geometry.item.textLeftMargin
                anchors.right: unreadBadge.visible ? unreadBadge.left : parent.right
                anchors.rightMargin: unreadBadge.visible ? root.geometry.item.badgeGap : root.geometry.item.paddings
                anchors.top: nameText.bottom
                anchors.topMargin: root.geometry.item.messageTopMargin
                text: model.typing && model.typing.length > 0 ? model.typing : (lastMessage
                      && lastMessage.length > 0 ? lastMessage : "No messages yet")
                font.pixelSize: root.geometry.item.messageFontSize
                color: model.typing && model.typing.length > 0 ? Styles.primaryColor : Styles.secondaryTextColor
                elide: Text.ElideRight
            }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: root.geometry.borderWidth
                color: Styles.borderColor
            }

            MouseArea {
                id: rowArea
                anchors.fill: parent
                acceptedButtons: Qt.LeftButton | Qt.RightButton
                onClicked: function (mouse) {
                    if (mouse.button === Qt.RightButton) {
                        chatMenu.openFor(chatId, name, model.isGroup, model.pinned, model.isOwner)
                    } else {
                        chatVM.openChatById(chatId)
                        appVM.setCurrentPage(ContextModel.CHAT_PAGE)
                    }
                }
                onPressAndHold: chatMenu.openFor(chatId, name, model.isGroup, model.pinned, model.isOwner)
            }
        }
    }

    Column {
        visible: chatList.count === 0
        anchors.centerIn: chatList
        spacing: root.geometry.emptyState.spacing

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "No chats yet"
            font.pixelSize: root.geometry.emptyState.fontSize
            color: Styles.secondaryTextColor
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Start your first conversation"
            font.pixelSize: root.geometry.emptyState.fontSize
            font.weight: Font.Medium
            color: Styles.primaryColor

            MouseArea {
                anchors.fill: parent
                anchors.margins: root.geometry.emptyState.touchMargin
                cursorShape: Qt.PointingHandCursor
                onClicked: {
                    newChatDialog.text = ""
                    newChatDialog.open()
                }
            }
        }
    }

    component ChatMenuItem: MenuItem {
        id: mi
        property color textColor: Styles.baseTextColor

        implicitHeight: root.geometry.menu.itemHeight

        contentItem: Text {
            text: mi.text
            font.pixelSize: root.geometry.menu.itemFontSize
            color: mi.textColor
            verticalAlignment: Text.AlignVCenter
            leftPadding: root.geometry.menu.itemLeftPadding
        }
        background: Rectangle {
            radius: root.geometry.menu.itemRadius
            color: (mi.highlighted
                    || mi.down) ? Styles.pressedBackground : "transparent"
        }
    }

    Menu {
        id: chatMenu
        property var chatId
        property string chatName: ""
        property bool chatPinned: false
        property bool chatIsGroup: false
        property bool chatIsOwner: false

        width: root.geometry.menu.width
        padding: root.geometry.menu.padding

        background: Rectangle {
            radius: root.geometry.menu.radius
            color: Styles.basePanelColor
            border.width: root.geometry.borderWidth
            border.color: Styles.borderColor
        }

        function openFor(id, name, isGroup, pinned, isOwner) {
            chatId = id
            chatName = name
            chatIsGroup = isGroup === true
            chatPinned = pinned === true
            chatIsOwner = isOwner === true
            popup()
        }

        ChatMenuItem {
            text: chatMenu.chatPinned ? "Unpin" : "Pin to top"
            onTriggered: chatVM.pinChat(chatMenu.chatId, !chatMenu.chatPinned)
        }

        ChatMenuItem {
            visible: chatMenu.chatIsOwner
            height: visible ? implicitHeight : 0
            text: "Rename group"
            onTriggered: {
                renameDialog.chatId = chatMenu.chatId
                renameDialog.text = chatMenu.chatName
                renameDialog.open()
            }
        }

        ChatMenuItem {
            visible: chatMenu.chatIsGroup
            height: visible ? implicitHeight : 0
            text: "Leave group"
            textColor: Styles.negativeColor
            onTriggered: {
                leaveDialog.chatId = chatMenu.chatId
                leaveDialog.chatName = chatMenu.chatName
                leaveDialog.open()
            }
        }
    }

    component BaseDialog: ThemedDialog {
        width: Math.min(root.width - 2 * root.geometry.dialog.sideMargin,
                        root.geometry.dialog.maxWidth)
        standardButtons: Dialog.Cancel | Dialog.Ok
    }

    component NameDialog: BaseDialog {
        id: dlg
        property alias text: field.text
        property string placeholder: ""
        property string description: ""
        acceptEnabled: field.text.trim().length > 0

        contentItem: Column {
            spacing: root.geometry.dialog.spacing
            Text {
                width: parent.width
                text: dlg.description
                wrapMode: Text.WordWrap
                font.pixelSize: root.geometry.dialog.descriptionFontSize
                color: Styles.secondaryTextColor
            }
            TextField {
                id: field
                width: parent.width
                height: root.geometry.dialog.fieldHeight
                placeholderText: dlg.placeholder
                placeholderTextColor: Styles.secondaryTextColor
                color: Styles.baseTextColor
                selectionColor: Styles.primaryColor
                selectedTextColor: Styles.basePanelColor
                font.pixelSize: root.geometry.dialog.fieldFontSize
                leftPadding: root.geometry.dialog.fieldSidePadding
                rightPadding: root.geometry.dialog.fieldSidePadding
                background: Rectangle {
                    radius: root.geometry.dialog.fieldRadius
                    color: Styles.secondaryBackground
                    border.width: field.activeFocus ? root.geometry.dialog.fieldFocusBorderWidth : 0
                    border.color: Styles.primaryColor
                }
                onAccepted: if (dlg.acceptEnabled) dlg.accept()
            }
        }

        onOpened: field.forceActiveFocus()
    }

    BaseDialog {
        id: newChatDialog
        property alias text: groupName.text
        property var contacts: []
        property var selected: []
        acceptEnabled: groupName.text.trim().length > 0 && selected.length > 0

        title: "New group"

        function toggle(userId) {
            var s = selected.slice()
            var i = s.indexOf(userId)
            if (i >= 0)
                s.splice(i, 1)
            else
                s.push(userId)
            selected = s
        }

        onAboutToShow: {
            contacts = chatVM.contacts()
            selected = []
        }
        onOpened: groupName.forceActiveFocus()

        contentItem: Column {
            spacing: root.geometry.dialog.spacing

            TextField {
                id: groupName
                width: parent.width
                height: root.geometry.dialog.fieldHeight
                placeholderText: "Group name"
                placeholderTextColor: Styles.secondaryTextColor
                color: Styles.baseTextColor
                selectionColor: Styles.primaryColor
                selectedTextColor: Styles.basePanelColor
                font.pixelSize: root.geometry.dialog.fieldFontSize
                leftPadding: root.geometry.dialog.fieldSidePadding
                rightPadding: root.geometry.dialog.fieldSidePadding
                background: Rectangle {
                    radius: root.geometry.dialog.fieldRadius
                    color: Styles.secondaryBackground
                    border.width: groupName.activeFocus ? root.geometry.dialog.fieldFocusBorderWidth : 0
                    border.color: Styles.primaryColor
                }
            }

            Text {
                width: parent.width
                wrapMode: Text.WordWrap
                font.pixelSize: root.geometry.dialog.descriptionFontSize
                color: Styles.secondaryTextColor
                text: newChatDialog.contacts.length === 0
                      ? "You have no conversations yet. Start a chat with someone first, then you can add them to a group."
                      : "Choose members (" + newChatDialog.selected.length + " selected)"
            }

            ListView {
                width: parent.width
                height: Math.min(contentHeight, 240)
                clip: true
                model: newChatDialog.contacts

                delegate: Rectangle {
                    id: contactRow
                    readonly property bool picked: newChatDialog.selected.indexOf(modelData.userId) >= 0

                    width: ListView.view.width
                    height: root.geometry.dialog.contactRowHeight
                    radius: root.geometry.dialog.fieldRadius
                    color: rowArea.pressed || rowArea.containsMouse ? Styles.chat.memberHover : "transparent"

                    Rectangle {
                        id: checkBox
                        anchors.left: parent.left
                        anchors.leftMargin: root.geometry.dialog.fieldSidePadding
                        anchors.verticalCenter: parent.verticalCenter
                        width: root.geometry.dialog.checkSize
                        height: width
                        radius: root.geometry.dialog.checkRadius
                        color: contactRow.picked ? Styles.primaryColor : "transparent"
                        border.width: root.geometry.dialog.checkBorderWidth
                        border.color: contactRow.picked ? Styles.primaryColor : Styles.secondaryTextColor

                        Text {
                            anchors.centerIn: parent
                            visible: contactRow.picked
                            text: "\u2713"
                            font.pixelSize: root.geometry.dialog.checkFontSize
                            font.bold: true
                            color: Styles.onPrimaryTextColor
                        }
                    }

                    Text {
                        anchors.left: checkBox.right
                        anchors.leftMargin: root.geometry.dialog.fieldSidePadding
                        anchors.right: parent.right
                        anchors.rightMargin: root.geometry.dialog.fieldSidePadding
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData.name
                        elide: Text.ElideRight
                        font.pixelSize: root.geometry.dialog.fieldFontSize
                        color: Styles.baseTextColor
                    }

                    MouseArea {
                        id: rowArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: newChatDialog.toggle(modelData.userId)
                    }
                }
            }
        }

        onAccepted: {
            var n = text.trim()
            if (n.length > 0 && selected.length > 0)
                chatVM.createGroup(n, selected)
        }
    }

    NameDialog {
        id: renameDialog
        property int chatId: -1
        title: "Rename group"
        placeholder: "Group name"
        description: "Everyone in the group will see the new name."
        onAccepted: chatVM.renameGroup(chatId, text)
    }

    BaseDialog {
        id: leaveDialog
        property var chatId
        property string chatName: ""
        title: "Leave this group?"
        acceptColor: Styles.negativeColor

        contentItem: Text {
            text: "You will stop receiving messages from " + leaveDialog.chatName
                  + ". If you are the owner, ownership passes to the longest-standing member."
            wrapMode: Text.WordWrap
            font.pixelSize: root.geometry.dialog.descriptionFontSize
            color: Styles.secondaryTextColor
        }
        onAccepted: chatVM.leaveGroup(chatId)
    }
}
