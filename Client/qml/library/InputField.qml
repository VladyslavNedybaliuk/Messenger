import QtQuick

Rectangle {
    id: field
    height: Geometry.inputField.height
    radius: Geometry.inputField.radius
    color: Styles.inputField.colorSecondary

    property alias placeholderText: input.placeholderText
    property alias iconText: icon.text
    property alias echoMode: input.echoMode
    property alias inputMethodHints: input.inputMethodHints
    property alias text: input.text

    Rectangle {
        anchors.fill: parent
        radius: parent.radius
        color: "transparent"
        border.color: Styles.inputField.colorPrimary
        border.width: input.activeFocus ? Geometry.inputField.focusBorderWidth : 0
        Behavior on border.width {
            NumberAnimation {
                duration: Geometry.inputField.focusAnimationDuration
            }
        }
    }

    Text {
        id: icon
        anchors.left: parent.left
        anchors.leftMargin: Geometry.inputField.iconLeftMargin
        anchors.verticalCenter: parent.verticalCenter
        font.pixelSize: Geometry.inputField.iconFontSize
        color: Styles.inputField.colorMuted
    }

    TextInput {
        id: input
        anchors {
            left: icon.right
            leftMargin: Geometry.inputField.textLeftMargin
            right: parent.right
            rightMargin: Geometry.inputField.textRightMargin
            verticalCenter: parent.verticalCenter
        }
        font.pixelSize: Geometry.inputField.fontSize
        color: Styles.inputField.colorForeground
        selectionColor: Styles.inputField.colorPrimary

        property string placeholderText: ""

        Text {
            anchors.fill: parent
            text: input.placeholderText
            font: input.font
            color: Styles.inputField.colorMuted
            visible: !input.text && !input.activeFocus
        }
    }
}
