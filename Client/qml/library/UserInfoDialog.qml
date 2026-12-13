import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ThemedDialog {
    id: dialog

    property int userId: -1
    property var info: ({})
    readonly property bool canMessage: userId >= 0
                                       && !(chatVM.currentChat.user.id === userId
                                            && !chatVM.currentChat.isGroup)
    readonly property var rows: {
        const list = []
        if (info.login)
            list.push({ "label": "Username", "value": "@" + info.login })
        if (info.about)
            list.push({ "label": "About", "value": info.about })
        if (info.birthday)
            list.push({ "label": "Birthday", "value": info.birthday })
        return list
    }

    function show(id) {
        userId = id
        info = chatVM.userInfo(id)
        chatVM.requestUserInfo(id)
        open()
    }

    modal: true
    anchors.centerIn: Overlay.overlay
    width: Math.min(parent.width - Geometry.chatPage.dialog.sideMargin, Geometry.chatPage.dialog.maxWidth)
    standardButtons: Dialog.Close

    Connections {
        target: chatVM
        function onUserInfoChanged() {
            if (dialog.visible)
                dialog.info = chatVM.userInfo(dialog.userId)
        }
    }

    contentItem: ColumnLayout {
        spacing: Geometry.userInfo.spacing

        Avatar {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: Geometry.userInfo.avatarSize
            Layout.preferredHeight: Geometry.userInfo.avatarSize
            name: dialog.info.name ? dialog.info.name : ""
            source: dialog.info.avatarUrl ? dialog.info.avatarUrl : ""
        }

        Text {
            Layout.alignment: Qt.AlignHCenter
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            elide: Text.ElideRight
            text: dialog.info.name ? dialog.info.name : ""
            font.pixelSize: Geometry.userInfo.nameFontSize
            font.bold: true
            color: Styles.chat.text
        }

        Text {
            Layout.alignment: Qt.AlignHCenter
            text: dialog.info.status ? dialog.info.status : ""
            font.pixelSize: Geometry.userInfo.statusFontSize
            color: dialog.info.online ? Styles.onlineColor : Styles.chat.mutedText
        }

        PrimaryButton {
            Layout.fillWidth: true
            Layout.preferredHeight: Geometry.auth.button.height
            visible: dialog.canMessage
            text: "Message"
            onClicked: {
                chatVM.openDirectChat(dialog.userId)
                dialog.close()
            }
        }

        Repeater {
            model: dialog.rows

            delegate: ColumnLayout {
                Layout.fillWidth: true
                spacing: Geometry.userInfo.rowSpacing

                Text {
                    text: modelData.label
                    font.pixelSize: Geometry.userInfo.labelFontSize
                    color: Styles.chat.mutedText
                }
                Text {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: modelData.value
                    font.pixelSize: Geometry.userInfo.valueFontSize
                    color: Styles.chat.text
                }
            }
        }
    }
}
