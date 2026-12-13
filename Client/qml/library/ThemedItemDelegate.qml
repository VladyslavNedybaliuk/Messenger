import QtQuick
import QtQuick.Controls

ItemDelegate {
    id: row

    implicitHeight: Geometry.chatList.dialog.contactRowHeight

    background: Rectangle {
        radius: Geometry.chatList.dialog.fieldRadius
        color: row.down || row.hovered ? Styles.chat.memberHover : "transparent"
    }

    contentItem: Text {
        text: row.text
        elide: Text.ElideRight
        verticalAlignment: Text.AlignVCenter
        font.pixelSize: Geometry.chatList.dialog.fieldFontSize
        color: Styles.baseTextColor
    }
}
