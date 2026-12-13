import QtQuick
import QtQuick.Controls

Dialog {
    id: base

    property color acceptColor: Styles.primaryColor
    property bool acceptEnabled: true

    modal: true
    anchors.centerIn: Overlay.overlay

    Overlay.modal: Rectangle {
        color: Styles.overlayColor
    }

    background: Rectangle {
        radius: Geometry.chatList.dialog.radius
        color: Styles.basePanelColor
        border.width: Geometry.chatList.borderWidth
        border.color: Styles.borderColor
    }

    header: Text {
        visible: base.title.length > 0
        height: visible ? implicitHeight : 0
        text: base.title
        font.pixelSize: Geometry.chatList.dialog.titleFontSize
        font.weight: Font.DemiBold
        color: Styles.baseTextColor
        leftPadding: Geometry.chatList.dialog.headerSidePadding
        rightPadding: Geometry.chatList.dialog.headerSidePadding
        topPadding: Geometry.chatList.dialog.headerTopPadding
        bottomPadding: Geometry.chatList.dialog.headerBottomPadding
        elide: Text.ElideRight
    }

    footer: DialogButtonBox {
        background: Rectangle {
            color: "transparent"
        }
        delegate: Button {
            id: btn
            implicitHeight: Geometry.chatList.dialog.buttonHeight
            enabled: DialogButtonBox.buttonRole !== DialogButtonBox.AcceptRole || base.acceptEnabled
            opacity: enabled ? 1.0 : 0.4
            background: Rectangle {
                radius: Geometry.chatList.dialog.buttonRadius
                color: btn.pressed ? Styles.pressedBackground : "transparent"
            }
            contentItem: Text {
                text: btn.text
                font.pixelSize: Geometry.chatList.dialog.buttonFontSize
                font.weight: Font.Medium
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                color: DialogButtonBox.buttonRole === DialogButtonBox.AcceptRole ? base.acceptColor : Styles.secondaryTextColor
            }
        }
    }
}
