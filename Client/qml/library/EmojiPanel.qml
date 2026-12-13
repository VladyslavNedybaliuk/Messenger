import QtQuick 2.15

Rectangle {
    id: root

    signal picked(string emoji)

    color: Styles.chat.panelBackground

    readonly property var emojis: ["😀", "😃", "😄", "😁", "😆", "😅", "😂", "🤣", "😊", "😇", "🙂", "🙃", "😉", "😌", "😍", "🥰", "😘", "😗", "😋", "😛", "😜", "🤪", "😝", "🤗", "🤭", "🤔", "🤐", "😐", "😑", "😶", "😏", "😒", "🙄", "😬", "😴", "😷", "🤒", "🤕", "🤢", "🥵", "🥶", "😵", "🤯", "🤠", "😎", "🤓", "🧐", "😕", "😟", "🙁", "😮", "😲", "😳", "🥺", "😦", "😨", "😰", "😥", "😢", "😭", "😱", "😖", "😞", "😓", "😩", "😫", "🥱", "😤", "😡", "😠", "🤬", "👍", "👎", "👌", "🤞", "🤟", "🤘", "👋", "👏", "🙌", "🙏", "💪", "👀", "🧡", "💛", "💚", "💙", "💜", "🖤", "💔", "💯", "🔥", "✨", "🎉", "🎂", "🎁", "☕", "🍕", "🍔", "🍟", "🍎", "🌹", "🌞", "🌙", "⭐", "❤️"]

    Rectangle {
        anchors.top: parent.top
        width: parent.width
        height: Geometry.chatPage.borderWidth
        color: Styles.chat.headerBorder
    }

    GridView {
        anchors.fill: parent
        anchors.margins: Geometry.chatPage.emoji.padding
        cellWidth: Geometry.chatPage.emoji.cellSize
        cellHeight: Geometry.chatPage.emoji.cellSize
        clip: true
        model: root.emojis

        delegate: Item {
            width: GridView.view.cellWidth
            height: GridView.view.cellHeight

            Text {
                anchors.centerIn: parent
                text: modelData
                font.pixelSize: Geometry.chatPage.emoji.fontSize
            }

            MouseArea {
                anchors.fill: parent
                cursorShape: Qt.PointingHandCursor
                onClicked: root.picked(modelData)
            }
        }
    }
}
