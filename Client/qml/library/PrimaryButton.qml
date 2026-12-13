import QtQuick

Rectangle {
    id: button

    property alias text: label.text
    signal clicked

    width: parent ? parent.width : implicitWidth
    height: Geometry.auth.button.height
    radius: Geometry.auth.button.radius
    opacity: enabled ? 1.0 : Geometry.auth.button.disabledOpacity
    scale: area.pressed ? Geometry.auth.button.pressedScale : 1.0

    gradient: Gradient {
        orientation: Gradient.Horizontal
        GradientStop {
            position: 0.0
            color: Styles.gradientStart
        }
        GradientStop {
            position: 1.0
            color: Styles.gradientEnd
        }
    }

    Behavior on opacity {
        NumberAnimation {
            duration: Geometry.auth.button.fadeDuration
        }
    }
    Behavior on scale {
        NumberAnimation {
            duration: Geometry.auth.button.pressDuration
        }
    }

    Rectangle {
        anchors.fill: parent
        radius: parent.radius
        color: Styles.pressedOverlayColor
        visible: area.pressed
    }

    Text {
        id: label
        anchors.centerIn: parent
        font.pixelSize: Geometry.auth.button.fontSize
        font.weight: Font.DemiBold
        color: Styles.onPrimaryTextColor
    }

    MouseArea {
        id: area
        anchors.fill: parent
        enabled: button.enabled
        cursorShape: Qt.PointingHandCursor
        onClicked: button.clicked()
    }
}
