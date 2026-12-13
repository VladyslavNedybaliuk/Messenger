import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Dialogs
import Client.ContextModel 1.0

PageTemplate {
    id: root

    property int replyToId: -1
    property string replyToSender: ""
    property string replyToText: ""
    property bool searchOpen: false
    property bool emojiOpen: false
    property int flashId: -1

    function startReply(id, sender, text) {
        replyToId = id
        replyToSender = sender
        replyToText = text
        messageInput.forceActiveFocus()
    }

    function cancelReply() {
        replyToId = -1
        replyToSender = ""
        replyToText = ""
    }

    function sendCurrent() {
        if (messageInput.text.trim().length === 0)
            return
        messageVM.sendMessage(messageInput.text, root.replyToId)
        messageInput.clear()
        cancelReply()
        emojiOpen = false
    }

    function goToMessage(id) {
        var row = messageVM.indexOfMessage(id)
        if (row >= 0) {
            chatList.positionViewAtIndex(row, ListView.Center)
            flashId = id
            flashTimer.restart()
        } else {
            messageVM.jumpToMessage(chatVM.currentChat.id, id)
        }
    }

    function closeSearch() {
        searchOpen = false
        inChatSearchField.text = ""
        messageVM.clearSearch()
    }

    function copyText(value) {
        clipboardHelper.text = value
        clipboardHelper.selectAll()
        clipboardHelper.copy()
    }

    function openMessageMenu(id, content, outgoing, sender) {
        messageMenu.messageId = id
        messageMenu.content = content
        messageMenu.sender = outgoing ? "You" : sender
        messageMenu.popup()
    }

    function openHeaderInfo() {
        if (chatVM.currentChat.isGroup)
            groupInfo.open()
        else if (chatVM.currentChat.user.id >= 0)
            userInfo.show(chatVM.currentChat.user.id)
    }

    background: Rectangle {
        color: Styles.chat.background
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: Geometry.chatPage.header.height
            color: Styles.chat.headerBackground

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: Geometry.chatPage.header.sidePadding
                anchors.rightMargin: Geometry.chatPage.header.sidePadding
                spacing: Geometry.chatPage.header.spacing

                Text {
                    text: "\u2190"
                    font.pixelSize: Geometry.chatPage.header.backFontSize
                    color: Styles.chat.headerIcon
                    MouseArea {
                        anchors.fill: parent
                        anchors.margins: Geometry.chatPage.backTouchMargin
                        onClicked: appVM.openPreviousPage()
                    }
                }

                Avatar {
                    Layout.preferredWidth: Geometry.chatPage.header.avatarSize
                    Layout.preferredHeight: Geometry.chatPage.header.avatarSize
                    Layout.alignment: Qt.AlignVCenter

                    name: chatVM.currentChat.name
                    source: chatVM.currentChat.avatarUrl ? chatVM.currentChat.avatarUrl : ""

                    MouseArea {
                        anchors.fill: parent
                        onClicked: root.openHeaderInfo()
                    }
                }

                ColumnLayout {
                    spacing: 0
                    Text {
                        text: chatVM.currentChat.name
                        font.pixelSize: Geometry.chatPage.header.nameFontSize
                        font.bold: true
                        color: Styles.chat.headerTitle

                        MouseArea {
                            anchors.fill: parent
                            onClicked: root.openHeaderInfo()
                        }
                    }
                    Text {
                        text: chatVM.typingText.length > 0 ? chatVM.typingText : chatVM.currentChat.user.lastSeen
                        font.pixelSize: Geometry.chatPage.header.statusFontSize
                        color: chatVM.typingText.length > 0 ? Styles.chat.accent : Styles.chat.mutedText

                        MouseArea {
                            anchors.fill: parent
                            onClicked: root.openHeaderInfo()
                        }
                    }
                }

                Item {
                    Layout.fillWidth: true
                }

                Text {
                    text: "\uD83D\uDD0D"
                    font.pixelSize: Geometry.chatPage.header.actionIconFontSize
                    color: Styles.chat.accent

                    MouseArea {
                        anchors.fill: parent
                        anchors.margins: Geometry.chatPage.backTouchMargin
                        onClicked: {
                            if (root.searchOpen) {
                                root.closeSearch()
                            } else {
                                root.searchOpen = true
                                inChatSearchField.forceActiveFocus()
                            }
                        }
                    }
                }
                Text {
                    text: "\u260E"
                    font.pixelSize: Geometry.chatPage.header.actionIconFontSize
                    color: Styles.chat.accent
                    opacity: Geometry.chatPage.header.unavailableIconOpacity

                    MouseArea {
                        anchors.fill: parent
                        anchors.margins: Geometry.chatPage.backTouchMargin
                        onClicked: ToolTip.show("Voice calls are not available yet", Geometry.chatPage.header.noticeTimeout)
                    }
                }
                Text {
                    text: "\uD83D\uDCF9"
                    font.pixelSize: Geometry.chatPage.header.actionIconFontSize
                    color: Styles.chat.accent
                    opacity: Geometry.chatPage.header.unavailableIconOpacity

                    MouseArea {
                        anchors.fill: parent
                        anchors.margins: Geometry.chatPage.backTouchMargin
                        onClicked: ToolTip.show("Video calls are not available yet", Geometry.chatPage.header.noticeTimeout)
                    }
                }
            }

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: Geometry.chatPage.borderWidth
                color: Styles.chat.headerBorder
            }
        }

        Rectangle {
            visible: root.searchOpen
            Layout.fillWidth: true
            Layout.preferredHeight: visible ? Geometry.chatPage.searchBar.height : 0
            color: Styles.chat.headerBackground

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: Geometry.chatPage.searchBar.sidePadding
                anchors.rightMargin: Geometry.chatPage.searchBar.sidePadding
                spacing: Geometry.chatPage.searchBar.spacing

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: Geometry.chatPage.searchBar.fieldHeight
                    radius: Geometry.chatPage.searchBar.fieldRadius
                    color: Styles.chat.composerField

                    TextInput {
                        id: inChatSearchField
                        anchors.fill: parent
                        anchors.leftMargin: Geometry.chatPage.searchBar.fieldSidePadding
                        anchors.rightMargin: Geometry.chatPage.searchBar.fieldSidePadding
                        verticalAlignment: TextInput.AlignVCenter
                        font.pixelSize: Geometry.chatPage.searchBar.fontSize
                        color: Styles.chat.bodyText
                        clip: true
                        onTextChanged: messageVM.searchMessages(text, chatVM.currentChat.id)
                        Keys.onEscapePressed: root.closeSearch()

                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Search in this chat"
                            color: Styles.chat.placeholder
                            visible: parent.text.length === 0
                            font.pixelSize: Geometry.chatPage.searchBar.fontSize
                        }
                    }
                }

                Text {
                    text: "\u2715"
                    font.pixelSize: Geometry.chatPage.searchBar.closeFontSize
                    color: Styles.chat.headerIcon

                    MouseArea {
                        anchors.fill: parent
                        anchors.margins: Geometry.chatPage.backTouchMargin
                        onClicked: root.closeSearch()
                    }
                }
            }

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: Geometry.chatPage.borderWidth
                color: Styles.chat.headerBorder
            }
        }

        Rectangle {
            id: searchResults
            readonly property bool active: root.searchOpen && inChatSearchField.text.trim().length > 0
            visible: active
            Layout.fillWidth: true
            Layout.preferredHeight: visible ? Math.min(Math.max(resultsList.contentHeight, Geometry.chatPage.searchBar.resultHeight), Geometry.chatPage.searchBar.resultsMaxHeight) : 0
            color: Styles.chat.panelBackground

            ListView {
                id: resultsList
                anchors.fill: parent
                clip: true
                model: messageVM.searchResults

                header: Item {
                    width: resultsList.width
                    height: resultsList.count > 0 ? Geometry.chatPage.searchBar.countHeight : 0
                    visible: resultsList.count > 0

                    Text {
                        anchors.left: parent.left
                        anchors.leftMargin: Geometry.chatPage.searchBar.sidePadding
                        anchors.verticalCenter: parent.verticalCenter
                        text: resultsList.count + (resultsList.count === 1 ? " result" : " results")
                        font.pixelSize: Geometry.chatPage.searchBar.resultTextFontSize
                        font.weight: Font.Medium
                        color: Styles.chat.mutedText
                    }
                }

                delegate: Rectangle {
                    width: resultsList.width
                    height: Geometry.chatPage.searchBar.resultHeight
                    color: resultArea.containsMouse ? Styles.chat.memberHover : "transparent"

                    Column {
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.leftMargin: Geometry.chatPage.searchBar.sidePadding
                        anchors.rightMargin: Geometry.chatPage.searchBar.sidePadding
                        spacing: Geometry.chatPage.searchBar.resultSpacing

                        Item {
                            width: parent.width
                            height: senderLabel.implicitHeight

                            Text {
                                id: senderLabel
                                anchors.left: parent.left
                                anchors.right: resultTime.left
                                anchors.rightMargin: Geometry.chatPage.searchBar.spacing
                                text: model.isOwn ? "You" : model.sender
                                elide: Text.ElideRight
                                font.pixelSize: Geometry.chatPage.searchBar.resultTitleFontSize
                                font.bold: true
                                color: Styles.chat.accent
                            }

                            Text {
                                id: resultTime
                                anchors.right: parent.right
                                anchors.verticalCenter: senderLabel.verticalCenter
                                text: model.time
                                font.pixelSize: Geometry.chatPage.searchBar.resultTextFontSize
                                color: Styles.chat.mutedText
                            }
                        }

                        HighlightedText {
                            width: parent.width
                            snippet: model.snippet
                            highlightColor: Styles.chat.accent
                            font.pixelSize: Geometry.chatPage.searchBar.resultTextFontSize
                            color: Styles.chat.text
                        }
                    }

                    Rectangle {
                        anchors.bottom: parent.bottom
                        width: parent.width
                        height: Geometry.chatPage.borderWidth
                        color: Styles.chat.headerBorder
                    }

                    MouseArea {
                        id: resultArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            var id = model.messageId
                            root.closeSearch()
                            root.goToMessage(id)
                        }
                    }
                }

                Text {
                    anchors.centerIn: parent
                    visible: resultsList.count === 0
                    text: "Nothing found"
                    font.pixelSize: Geometry.chatPage.searchBar.resultTextFontSize
                    color: Styles.chat.mutedText
                }
            }

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: Geometry.chatPage.borderWidth
                color: Styles.chat.headerBorder
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

        ListView {
            id: chatList
            anchors.fill: parent
            model: messageVM.messages

            spacing: Geometry.chatPage.messages.spacing
            clip: true
            topMargin: Geometry.chatPage.messages.margins
            bottomMargin: Geometry.chatPage.messages.margins
            leftMargin: Geometry.chatPage.messages.margins
            rightMargin: Geometry.chatPage.messages.margins

            readonly property real distanceToEnd: originY + contentHeight + bottomMargin - height - contentY
            readonly property bool nearEnd: count === 0 || distanceToEnd < Geometry.chatPage.scrollButton.hideDistance

            property bool stickToEnd: false

            function scrollToEnd() {
                stickToEnd = true
                positionViewAtEnd()
                Qt.callLater(positionViewAtEnd)
                settleTimer.restart()
                stickTimer.restart()
            }

            Timer {
                id: settleTimer
                interval: Geometry.chatPage.bottomSettleDelay
                onTriggered: {
                    if (chatList.distanceToEnd > 0 && !messageVM.messages.hasMoreNewer)
                        chatList.positionViewAtEnd()
                }
            }

            Timer {
                id: stickTimer
                interval: Geometry.chatPage.bottomStickDuration
                onTriggered: {
                    if (chatList.stickToEnd && !messageVM.messages.hasMoreNewer)
                        chatList.positionViewAtEnd()
                    chatList.stickToEnd = false
                }
            }

            onContentHeightChanged: {
                if (stickToEnd && !messageVM.messages.hasMoreNewer)
                    positionViewAtEnd()
            }

            onMovementStarted: stickToEnd = false

            function maybeLoadMore() {
                if (count === 0)
                    return
                if (contentY - originY < Geometry.chatPage.loadThreshold)
                    messageVM.loadOlder()
                if (contentHeight - (contentY + height) < Geometry.chatPage.loadThreshold)
                    messageVM.loadNewer()
            }

            onContentYChanged: maybeLoadMore()

            Component.onCompleted: {
                if (!messageVM.messages.hasMoreNewer)
                    chatList.scrollToEnd()
            }

            Connections {
                target: messageVM.messages

                function onWindowReset() {
                    chatList.scrollToEnd()
                }
                function onLastRowAppended(outgoing) {
                    if (outgoing || chatList.nearEnd)
                        chatList.scrollToEnd()
                }
                function onOlderLoaded(count) {
                    chatList.stickToEnd = false
                    Qt.callLater(function () {
                        chatList.positionViewAtIndex(count, ListView.Beginning)
                    })
                }
                function onScrollToServerId(id) {
                    Qt.callLater(function () {
                        root.goToMessage(id)
                    })
                }
                function onPageLoaded() {
                    Qt.callLater(chatList.maybeLoadMore)
                }
            }

            delegate: Item {
                id: delegateRoot
                width: chatList.width - chatList.leftMargin - chatList.rightMargin
                height: contentColumn.implicitHeight

                readonly property real maxBubbleWidth: chatList.width * Geometry.chatPage.messages.maxWidthRatio

                Column {
                    id: contentColumn
                    width: parent.width
                    spacing: 0

                    Item {
                        visible: model.showDate
                        width: parent.width
                        height: visible ? Geometry.chatPage.dateBadge.rowHeight : 0

                        Rectangle {
                            anchors.centerIn: parent
                            width: dateLabel.implicitWidth + 2 * Geometry.chatPage.dateBadge.sidePadding
                            height: Geometry.chatPage.dateBadge.height
                            radius: Geometry.chatPage.dateBadge.radius
                            color: Styles.chat.dateBadge

                            Text {
                                id: dateLabel
                                anchors.centerIn: parent
                                text: model.date
                                font.pixelSize: Geometry.chatPage.dateBadge.fontSize
                                color: Styles.chat.dateBadgeText
                            }
                        }
                    }

                    Item {
                        visible: model.type === 1
                        width: parent.width
                        height: visible ? systemPill.height + 2 * Geometry.chatPage.systemBadge.rowSpacing : 0

                        Rectangle {
                            id: systemPill
                            anchors.centerIn: parent
                            width: Math.min(systemLabel.implicitWidth + 2 * Geometry.chatPage.systemBadge.sidePadding,
                                            parent.width * Geometry.chatPage.systemBadge.maxWidthRatio)
                            height: systemLabel.implicitHeight + 2 * Geometry.chatPage.systemBadge.vPadding
                            radius: Geometry.chatPage.systemBadge.radius
                            color: Styles.chat.dateBadge

                            Text {
                                id: systemLabel
                                anchors.centerIn: parent
                                width: parent.width - 2 * Geometry.chatPage.systemBadge.sidePadding
                                horizontalAlignment: Text.AlignHCenter
                                wrapMode: Text.WordWrap
                                text: model.content
                                font.pixelSize: Geometry.chatPage.systemBadge.fontSize
                                color: Styles.chat.dateBadgeText
                            }
                        }
                    }

                    Item {
                        visible: model.type !== 1
                        width: parent.width
                        height: visible ? bubble.height : 0

                        Rectangle {
                            id: bubble
                            readonly property int padding: Geometry.chatPage.bubble.padding

                            width: Math.min(
                                       Math.max(
                                           bubbleText.implicitWidth + 2 * padding,
                                           bubbleTimeStatusRow.implicitWidth + 2 * padding,
                                           bubbleSender.visible ? bubbleSender.implicitWidth + 2 * padding : 0,
                                           quote.visible ? quote.implicitWidth + 2 * padding : 0),
                                       delegateRoot.maxBubbleWidth)
                            height: bubbleColumn.implicitHeight + 2 * padding
                            radius: Geometry.chatPage.bubble.radius
                            anchors.right: model.outgoing ? parent.right : undefined
                            anchors.left: model.outgoing ? undefined : parent.left

                            gradient: model.outgoing ? bubbleGradient : null
                            color: model.outgoing ? "transparent" : Styles.chat.incomingBubble

                            Gradient {
                                id: bubbleGradient
                                GradientStop {
                                    position: 0.0
                                    color: Styles.chat.outgoingGradientStart
                                }
                                GradientStop {
                                    position: 1.0
                                    color: Styles.chat.outgoingGradientEnd
                                }
                            }

                            Rectangle {
                                anchors.fill: parent
                                radius: bubble.radius
                                color: Styles.chat.flash
                                visible: model.messageId > 0 && model.messageId === root.flashId
                            }

                            MouseArea {
                                anchors.fill: parent
                                acceptedButtons: Qt.LeftButton | Qt.RightButton
                                onClicked: function (mouse) {
                                    if (mouse.button === Qt.RightButton)
                                        root.openMessageMenu(model.messageId, model.content, model.outgoing, model.senderName)
                                }
                                onPressAndHold: root.openMessageMenu(model.messageId, model.content, model.outgoing, model.senderName)
                            }

                            ColumnLayout {
                                id: bubbleColumn
                                anchors.fill: parent
                                anchors.margins: bubble.padding
                                spacing: Geometry.chatPage.bubble.spacing

                                Text {
                                    id: bubbleSender
                                    visible: model.showSender === true
                                    text: model.senderName
                                    font.pixelSize: Geometry.chatPage.bubble.senderFontSize
                                    font.bold: true
                                    color: Styles.chat.accent
                                    elide: Text.ElideRight
                                    Layout.maximumWidth: delegateRoot.maxBubbleWidth - 2 * bubble.padding
                                }

                                Rectangle {
                                    id: quote
                                    visible: model.replyToId > 0
                                    Layout.fillWidth: true
                                    Layout.maximumWidth: delegateRoot.maxBubbleWidth - 2 * bubble.padding
                                    implicitWidth: Math.max(quoteSenderMetrics.width, quoteTextMetrics.width)
                                                   + Geometry.chatPage.quote.lineWidth + 3 * Geometry.chatPage.quote.padding
                                    implicitHeight: quoteColumn.implicitHeight + 2 * Geometry.chatPage.quote.padding
                                    radius: Geometry.chatPage.quote.radius
                                    color: model.outgoing ? Styles.chat.quoteBackgroundOutgoing : Styles.chat.quoteBackgroundIncoming

                                    TextMetrics {
                                        id: quoteSenderMetrics
                                        text: model.replySender
                                        font.pixelSize: Geometry.chatPage.quote.titleFontSize
                                        font.bold: true
                                    }
                                    TextMetrics {
                                        id: quoteTextMetrics
                                        text: model.replyText
                                        font.pixelSize: Geometry.chatPage.quote.textFontSize
                                    }

                                    Rectangle {
                                        width: Geometry.chatPage.quote.lineWidth
                                        height: parent.height
                                        color: model.outgoing ? Styles.chat.quoteLineOutgoing : Styles.chat.accent
                                    }

                                    Column {
                                        id: quoteColumn
                                        x: Geometry.chatPage.quote.lineWidth + Geometry.chatPage.quote.padding
                                        y: Geometry.chatPage.quote.padding
                                        width: parent.width - Geometry.chatPage.quote.lineWidth - 2 * Geometry.chatPage.quote.padding

                                        Text {
                                            width: parent.width
                                            text: model.replySender
                                            elide: Text.ElideRight
                                            font.pixelSize: Geometry.chatPage.quote.titleFontSize
                                            font.bold: true
                                            color: model.outgoing ? Styles.chat.quoteLineOutgoing : Styles.chat.accent
                                        }
                                        Text {
                                            width: parent.width
                                            text: model.replyText
                                            wrapMode: Text.WordWrap
                                            maximumLineCount: Geometry.chatPage.quote.maxLines
                                            elide: Text.ElideRight
                                            font.pixelSize: Geometry.chatPage.quote.textFontSize
                                            color: Styles.chat.text
                                        }
                                    }

                                    MouseArea {
                                        anchors.fill: parent
                                        onClicked: root.goToMessage(model.replyToId)
                                    }
                                }

                                Text {
                                    id: bubbleText
                                    text: model.content
                                    wrapMode: Text.WordWrap
                                    Layout.maximumWidth: delegateRoot.maxBubbleWidth - 2 * bubble.padding
                                    color: model.outgoing ? Styles.chat.outgoingText : Styles.chat.text
                                    font.pixelSize: Geometry.chatPage.bubble.textFontSize
                                }

                                RowLayout {
                                    id: bubbleTimeStatusRow
                                    Layout.alignment: Qt.AlignRight
                                    spacing: 4

                                    Text {
                                        text: model.time
                                        font.pixelSize: Geometry.chatPage.bubble.timeFontSize
                                        color: model.outgoing ? Styles.chat.outgoingMeta : Styles.chat.mutedText
                                        opacity: Geometry.chatPage.bubble.timeOpacity
                                    }

                                    Text {
                                        visible: model.outgoing
                                        text: model.status === 0 ? "🕓" : model.status === 1 ? (model.read ? "✓✓" : "✓") : "!"
                                        font.pixelSize: Geometry.chatPage.bubble.timeFontSize
                                        font.bold: model.status === 2
                                        color: model.status === 2 ? Styles.chat.failedStatus : (model.read ? Styles.chat.readStatus : Styles.chat.outgoingMeta)
                                        opacity: model.status === 0 ? Geometry.chatPage.bubble.pendingStatusOpacity : 1.0
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

            Rectangle {
                visible: !chatList.nearEnd || messageVM.messages.hasMoreNewer
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.margins: Geometry.chatPage.scrollButton.margin
                width: Geometry.chatPage.scrollButton.size
                height: Geometry.chatPage.scrollButton.size
                radius: width / 2
                color: Styles.chat.scrollButtonBackground
                border.width: Geometry.chatPage.borderWidth
                border.color: Styles.chat.headerBorder

                Text {
                    anchors.centerIn: parent
                    text: "\u2193"
                    font.pixelSize: Geometry.chatPage.scrollButton.fontSize
                    color: Styles.chat.scrollButtonIcon
                }

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        if (messageVM.messages.hasMoreNewer)
                            messageVM.goToLatest()
                        else
                            chatList.scrollToEnd()
                    }
                }
            }
        }

        Rectangle {
            visible: root.replyToId > 0
            Layout.fillWidth: true
            Layout.preferredHeight: visible ? Geometry.chatPage.replyBar.height : 0
            color: Styles.chat.composerBackground

            Rectangle {
                anchors.top: parent.top
                width: parent.width
                height: Geometry.chatPage.borderWidth
                color: Styles.chat.headerBorder
            }

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: Geometry.chatPage.replyBar.sidePadding
                anchors.rightMargin: Geometry.chatPage.replyBar.sidePadding
                spacing: Geometry.chatPage.replyBar.spacing

                Rectangle {
                    Layout.preferredWidth: Geometry.chatPage.replyBar.lineWidth
                    Layout.fillHeight: true
                    Layout.topMargin: 8
                    Layout.bottomMargin: 8
                    color: Styles.chat.accent
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 0

                    Text {
                        Layout.fillWidth: true
                        text: "Reply to " + root.replyToSender
                        elide: Text.ElideRight
                        font.pixelSize: Geometry.chatPage.replyBar.titleFontSize
                        font.bold: true
                        color: Styles.chat.accent
                    }
                    Text {
                        Layout.fillWidth: true
                        text: root.replyToText
                        elide: Text.ElideRight
                        maximumLineCount: 1
                        font.pixelSize: Geometry.chatPage.replyBar.textFontSize
                        color: Styles.chat.mutedText
                    }
                }

                Text {
                    text: "\u2715"
                    font.pixelSize: Geometry.chatPage.replyBar.closeFontSize
                    color: Styles.chat.headerIcon

                    MouseArea {
                        anchors.fill: parent
                        anchors.margins: Geometry.chatPage.replyBar.closeTouchMargin
                        onClicked: root.cancelReply()
                    }
                }
            }
        }

        EmojiPanel {
            visible: root.emojiOpen
            Layout.fillWidth: true
            Layout.preferredHeight: visible ? Geometry.chatPage.emoji.panelHeight : 0
            onPicked: function (emoji) {
                messageInput.insert(messageInput.cursorPosition, emoji)
                messageInput.forceActiveFocus()
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: Geometry.chatPage.composer.height
            color: Styles.chat.composerBackground

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: Geometry.chatPage.composer.sidePadding
                anchors.rightMargin: Geometry.chatPage.composer.sidePadding
                spacing: Geometry.chatPage.composer.spacing

                Text {
                    text: "\uD83D\uDCCE"
                    font.pixelSize: Geometry.chatPage.composer.attachFontSize
                    color: Styles.chat.accent
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: Geometry.chatPage.composer.fieldHeight
                    radius: Geometry.chatPage.composer.fieldRadius
                    color: Styles.chat.composerField

                    TextInput {
                        id: messageInput
                        anchors.fill: parent
                        anchors.leftMargin: Geometry.chatPage.composer.fieldSidePadding
                        anchors.rightMargin: Geometry.chatPage.composer.fieldSidePadding
                        verticalAlignment: TextInput.AlignVCenter
                        font.pixelSize: Geometry.chatPage.composer.fontSize
                        color: Styles.chat.bodyText
                        clip: true
                        onTextChanged: {
                            if (text.length > 0)
                                messageVM.userTyping()
                        }
                        Keys.onReturnPressed: root.sendCurrent()
                        Keys.onEnterPressed: root.sendCurrent()

                        Text {
                            anchors.verticalCenter: parent.verticalCenter
                            text: "Message"
                            color: Styles.chat.placeholder
                            visible: parent.text.length === 0
                            font.pixelSize: Geometry.chatPage.composer.fontSize
                        }
                    }
                }

                Row {
                    spacing: Geometry.chatPage.composer.toolsSpacing
                    Text {
                        text: "T"
                        font.pixelSize: Geometry.chatPage.composer.toolIconFontSize
                        color: Styles.chat.composerIcon
                        font.bold: true
                    }
                    Text {
                        text: "\u270F"
                        font.pixelSize: Geometry.chatPage.composer.toolIconFontSize
                        color: Styles.chat.composerIcon
                    }
                    Text {
                        text: "\uD83D\uDCAC"
                        font.pixelSize: Geometry.chatPage.composer.toolIconFontSize
                        color: Styles.chat.composerIcon
                    }
                    Text {
                        text: "\uD83D\uDE42"
                        font.pixelSize: Geometry.chatPage.composer.emojiFontSize
                        color: root.emojiOpen ? Styles.chat.accent : Styles.chat.composerIcon

                        MouseArea {
                            anchors.fill: parent
                            anchors.margins: Geometry.chatPage.backTouchMargin
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.emojiOpen = !root.emojiOpen
                        }
                    }
                }

                Rectangle {
                    width: Geometry.chatPage.composer.sendButtonSize
                    height: Geometry.chatPage.composer.sendButtonSize
                    radius: Geometry.chatPage.composer.sendButtonRadius
                    color: Styles.chat.accent

                    Text {
                        anchors.centerIn: parent
                        text: "\u27A4"
                        color: Styles.chat.outgoingText
                        font.pixelSize: Geometry.chatPage.composer.sendIconFontSize
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: root.sendCurrent()
                    }
                }
            }
        }
    }

    Connections {
        target: chatVM
        function onCurrentChatClosed() {
            appVM.openPreviousPage()
        }
        function onCurrentChatChanged() {
            root.cancelReply()
            root.emojiOpen = false
            if (root.searchOpen)
                root.closeSearch()
        }
    }

    Timer {
        id: flashTimer
        interval: Geometry.chatPage.flashDuration
        onTriggered: root.flashId = -1
    }

    TextEdit {
        id: clipboardHelper
        visible: false
    }

    component MessageMenuItem: MenuItem {
        id: mi
        implicitHeight: Geometry.chatPage.messageMenu.itemHeight

        contentItem: Text {
            text: mi.text
            font.pixelSize: Geometry.chatPage.messageMenu.itemFontSize
            color: mi.enabled ? Styles.chat.text : Styles.chat.mutedText
            verticalAlignment: Text.AlignVCenter
            leftPadding: Geometry.chatPage.messageMenu.itemLeftPadding
        }
        background: Rectangle {
            radius: Geometry.chatPage.messageMenu.itemRadius
            color: mi.highlighted ? Styles.chat.menuHover : "transparent"
        }
    }

    Menu {
        id: messageMenu
        property int messageId: -1
        property string content: ""
        property string sender: ""

        width: Geometry.chatPage.messageMenu.width
        padding: Geometry.chatPage.messageMenu.padding

        background: Rectangle {
            color: Styles.chat.menuBackground
            radius: Geometry.chatPage.messageMenu.itemRadius
            border.width: Geometry.chatPage.borderWidth
            border.color: Styles.chat.headerBorder
        }

        MessageMenuItem {
            text: "Reply"
            enabled: messageMenu.messageId > 0
            onTriggered: root.startReply(messageMenu.messageId, messageMenu.sender, messageMenu.content)
        }
        MessageMenuItem {
            text: "Copy"
            onTriggered: root.copyText(messageMenu.content)
        }
        MessageMenuItem {
            text: "Forward"
            onTriggered: {
                forwardDialog.text = messageMenu.content
                forwardDialog.open()
            }
        }
    }

    ThemedDialog {
        id: forwardDialog
        property string text: ""

        modal: true
        anchors.centerIn: Overlay.overlay
        width: Math.min(root.width - Geometry.chatPage.dialog.sideMargin, Geometry.chatPage.dialog.maxWidth)
        title: "Forward to"
        standardButtons: Dialog.Cancel

        contentItem: ListView {
            implicitHeight: Math.min(contentHeight, Geometry.chatPage.dialog.listMaxHeight)
            clip: true
            model: chatVM.chats

            delegate: ThemedItemDelegate {
                width: ListView.view.width
                text: model.name
                onClicked: {
                    messageVM.forwardMessage(model.chatId, forwardDialog.text)
                    forwardDialog.close()
                }
            }
        }
    }

    ThemedDialog {
        id: groupInfo
        modal: true
        anchors.centerIn: Overlay.overlay
        width: Math.min(root.width - Geometry.chatPage.dialog.sideMargin, Geometry.chatPage.dialog.maxWidth)
        title: chatVM.currentChat.name
        standardButtons: Dialog.Close

        contentItem: ColumnLayout {
            spacing: Geometry.chatPage.dialog.spacing

            Avatar {
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredWidth: Geometry.chatPage.dialog.groupAvatarSize
                Layout.preferredHeight: Geometry.chatPage.dialog.groupAvatarSize
                name: chatVM.currentChat.name
                source: chatVM.currentChat.avatarUrl ? chatVM.currentChat.avatarUrl : ""
            }

            Rectangle {
                visible: chatVM.canManageMembers
                Layout.fillWidth: true
                Layout.preferredHeight: Geometry.chatPage.dialog.member.actionHeight
                radius: Geometry.chatPage.dialog.member.actionRadius
                color: photoArea.containsMouse ? Styles.chat.ownerBadgeBackground : "transparent"

                Text {
                    anchors.centerIn: parent
                    text: "Change photo"
                    font.pixelSize: Geometry.chatPage.dialog.actionFontSize
                    font.weight: Font.Medium
                    color: Styles.chat.accent
                }

                MouseArea {
                    id: photoArea
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: groupPhotoDialog.open()
                }
            }

            Text {
                visible: chatVM.description.length > 0
                Layout.fillWidth: true
                text: chatVM.description
                wrapMode: Text.Wrap
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: Geometry.chatPage.dialog.descriptionFontSize
                color: Styles.chat.text
            }

            Rectangle {
                visible: chatVM.canManageMembers
                Layout.fillWidth: true
                Layout.preferredHeight: Geometry.chatPage.dialog.member.actionHeight
                radius: Geometry.chatPage.dialog.member.actionRadius
                color: descriptionArea.containsMouse ? Styles.chat.ownerBadgeBackground : "transparent"

                Text {
                    anchors.centerIn: parent
                    text: chatVM.description.length > 0 ? "Edit description" : "Add description"
                    font.pixelSize: Geometry.chatPage.dialog.actionFontSize
                    font.weight: Font.Medium
                    color: Styles.chat.accent
                }

                MouseArea {
                    id: descriptionArea
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        groupInfo.close()
                        descriptionDialog.open()
                    }
                }
            }

            Text {
                text: chatVM.members.length + " members"
                font.pixelSize: Geometry.chatPage.dialog.captionFontSize
                color: Styles.chat.mutedText
            }

            ListView {
                Layout.fillWidth: true
                Layout.preferredHeight: Math.min(contentHeight, Geometry.chatPage.dialog.listMaxHeight)
                clip: true
                spacing: Geometry.chatPage.dialog.member.listSpacing
                boundsBehavior: Flickable.StopAtBounds
                model: chatVM.members

                delegate: Rectangle {
                    id: memberRow
                    width: ListView.view.width
                    height: Geometry.chatPage.dialog.member.height
                    radius: Geometry.chatPage.dialog.member.radius
                    color: rowArea.containsMouse && !modelData.isSelf ? Styles.chat.memberHover : "transparent"

                    MouseArea {
                        id: rowArea
                        anchors.fill: parent
                        hoverEnabled: true
                        enabled: !modelData.isSelf
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            groupInfo.close()
                            userInfo.show(modelData.id)
                        }
                    }

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: Geometry.chatPage.dialog.member.sidePadding
                        anchors.rightMargin: Geometry.chatPage.dialog.member.sidePadding
                        spacing: Geometry.chatPage.dialog.member.spacing

                        Avatar {
                            Layout.preferredWidth: Geometry.chatPage.dialog.member.avatarSize
                            Layout.preferredHeight: Geometry.chatPage.dialog.member.avatarSize
                            name: modelData.name
                            source: modelData.avatarUrl ? modelData.avatarUrl : ""
                            online: modelData.online === true
                            indicatorBorderColor: memberRow.color.a > 0 ? memberRow.color : Styles.chat.headerBackground
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 0

                            Text {
                                Layout.fillWidth: true
                                text: modelData.name + (modelData.isSelf ? " (you)" : "")
                                elide: Text.ElideRight
                                font.pixelSize: Geometry.chatPage.dialog.member.nameFontSize
                                font.weight: Font.Medium
                                color: Styles.chat.text
                            }
                            Text {
                                Layout.fillWidth: true
                                text: "@" + modelData.login
                                visible: modelData.login !== undefined && modelData.login !== ""
                                elide: Text.ElideRight
                                font.pixelSize: Geometry.chatPage.dialog.member.subFontSize
                                color: Styles.chat.mutedText
                            }
                        }

                        Rectangle {
                            visible: modelData.isOwner
                            implicitWidth: ownerLabel.implicitWidth + Geometry.chatPage.dialog.member.badgeHPadding * 2
                            implicitHeight: ownerLabel.implicitHeight + Geometry.chatPage.dialog.member.badgeVPadding * 2
                            radius: height / 2
                            color: Styles.chat.ownerBadgeBackground

                            Text {
                                id: ownerLabel
                                anchors.centerIn: parent
                                text: "Owner"
                                font.pixelSize: Geometry.chatPage.dialog.member.badgeFontSize
                                font.weight: Font.Medium
                                color: Styles.chat.accent
                            }
                        }

                        Rectangle {
                            visible: modelData.isAdmin === true
                            implicitWidth: adminLabel.implicitWidth + Geometry.chatPage.dialog.member.badgeHPadding * 2
                            implicitHeight: adminLabel.implicitHeight + Geometry.chatPage.dialog.member.badgeVPadding * 2
                            radius: height / 2
                            color: Styles.chat.ownerBadgeBackground

                            Text {
                                id: adminLabel
                                anchors.centerIn: parent
                                text: "Admin"
                                font.pixelSize: Geometry.chatPage.dialog.member.badgeFontSize
                                font.weight: Font.Medium
                                color: Styles.chat.accent
                            }
                        }

                        Rectangle {
                            visible: modelData.canChangeRole === true
                            implicitWidth: roleLabel.implicitWidth + Geometry.chatPage.dialog.member.badgeHPadding * 2
                            Layout.preferredHeight: Geometry.chatPage.dialog.roleButtonHeight
                            radius: Geometry.chatPage.dialog.roleButtonRadius
                            color: roleArea.containsMouse ? Styles.chat.ownerBadgeBackground : "transparent"
                            border.width: 1
                            border.color: Styles.chat.accent

                            Text {
                                id: roleLabel
                                anchors.centerIn: parent
                                text: modelData.isAdmin ? "Demote" : "Promote"
                                font.pixelSize: Geometry.chatPage.dialog.member.badgeFontSize
                                font.weight: Font.Medium
                                color: Styles.chat.accent
                            }

                            MouseArea {
                                id: roleArea
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: chatVM.setMemberAdmin(modelData.id, !modelData.isAdmin)
                            }
                        }

                        Rectangle {
                            visible: modelData.canRemove === true
                            Layout.preferredWidth: Geometry.chatPage.dialog.member.removeSize
                            Layout.preferredHeight: Geometry.chatPage.dialog.member.removeSize
                            radius: width / 2
                            color: removeArea.containsMouse ? Styles.chat.removeHover : "transparent"

                            Text {
                                anchors.centerIn: parent
                                text: "\u2715"
                                font.pixelSize: Geometry.chatPage.dialog.member.subFontSize
                                color: Styles.dangerColor
                            }

                            MouseArea {
                                id: removeArea
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: chatVM.removeMember(modelData.id)
                            }
                        }
                    }
                }
            }

            Rectangle {
                visible: chatVM.canManageMembers
                Layout.fillWidth: true
                Layout.preferredHeight: Geometry.chatPage.dialog.member.actionHeight
                radius: Geometry.chatPage.dialog.member.actionRadius
                color: addArea.containsMouse ? Styles.chat.ownerBadgeBackground : "transparent"

                Text {
                    anchors.centerIn: parent
                    text: "+ Add member"
                    font.pixelSize: Geometry.chatPage.dialog.actionFontSize
                    font.weight: Font.Medium
                    color: Styles.chat.accent
                }

                MouseArea {
                    id: addArea
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        addMemberDialog.contacts = chatVM.addableContacts()
                        groupInfo.close()
                        addMemberDialog.open()
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: Geometry.chatPage.dialog.member.actionHeight
                radius: Geometry.chatPage.dialog.member.actionRadius
                color: leaveArea.containsMouse ? Styles.chat.removeHover : "transparent"

                Text {
                    anchors.centerIn: parent
                    text: "Leave group"
                    font.pixelSize: Geometry.chatPage.dialog.actionFontSize
                    font.weight: Font.Medium
                    color: Styles.dangerColor
                }

                MouseArea {
                    id: leaveArea
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: {
                        groupInfo.close()
                        leaveConfirm.open()
                    }
                }
            }
        }
    }

    ThemedDialog {
        id: descriptionDialog
        readonly property int limit: 256

        modal: true
        anchors.centerIn: Overlay.overlay
        width: Math.min(root.width - Geometry.chatPage.dialog.sideMargin, Geometry.chatPage.dialog.maxWidth)
        title: "Group description"
        standardButtons: Dialog.Save | Dialog.Cancel

        onAboutToShow: {
            descriptionField.text = chatVM.description
            descriptionField.forceActiveFocus()
        }
        onAccepted: chatVM.setGroupDescription(descriptionField.text)
        onClosed: groupInfo.open()

        contentItem: ColumnLayout {
            spacing: Geometry.chatPage.dialog.spacing

            TextArea {
                id: descriptionField
                Layout.fillWidth: true
                Layout.preferredHeight: Geometry.chatPage.dialog.descriptionFieldHeight
                wrapMode: TextEdit.Wrap
                placeholderText: "Describe the group"
                color: Styles.chat.text
                onTextChanged: {
                    if (length > descriptionDialog.limit)
                        remove(descriptionDialog.limit, length)
                }
            }

            Text {
                Layout.alignment: Qt.AlignRight
                text: descriptionField.length + " / " + descriptionDialog.limit
                font.pixelSize: Geometry.chatPage.dialog.captionFontSize
                color: Styles.chat.mutedText
            }
        }
    }

    FileDialog {
        id: groupPhotoDialog
        title: "Select group photo"
        nameFilters: ["Images (*.png *.jpg *.jpeg *.webp)"]
        onAccepted: chatVM.setGroupAvatar(selectedFile)
    }

    ThemedDialog {
        id: addMemberDialog
        property var contacts: []

        modal: true
        anchors.centerIn: Overlay.overlay
        width: Math.min(root.width - Geometry.chatPage.dialog.sideMargin, Geometry.chatPage.dialog.maxWidth)
        title: "Add member"
        standardButtons: Dialog.Cancel

        contentItem: ColumnLayout {
            spacing: Geometry.chatPage.dialog.addSpacing

            Text {
                visible: addMemberDialog.contacts.length === 0
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                text: "Everyone you have chatted with is already in this group."
                font.pixelSize: Geometry.chatPage.dialog.captionFontSize
                color: Styles.chat.mutedText
            }

            ListView {
                Layout.fillWidth: true
                Layout.preferredHeight: Math.min(contentHeight, Geometry.chatPage.dialog.listMaxHeight)
                clip: true
                model: addMemberDialog.contacts

                delegate: ThemedItemDelegate {
                    width: ListView.view.width
                    text: modelData.name
                    onClicked: {
                        chatVM.addMember(modelData.userId)
                        addMemberDialog.close()
                    }
                }
            }
        }
    }

    UserInfoDialog {
        id: userInfo
    }

    ThemedDialog {
        id: leaveConfirm
        modal: true
        anchors.centerIn: Overlay.overlay
        width: Math.min(root.width - Geometry.chatPage.dialog.sideMargin, Geometry.chatPage.dialog.maxWidth)
        title: "Leave this group?"
        standardButtons: Dialog.Cancel | Dialog.Ok

        contentItem: Text {
            wrapMode: Text.WordWrap
            text: "You will stop receiving messages. If you are the owner, ownership passes to the longest-standing member."
            font.pixelSize: Geometry.chatPage.dialog.actionFontSize
            color: Styles.chat.bodyText
        }
        onAccepted: chatVM.leaveGroup(chatVM.currentChat.id)
    }
}
