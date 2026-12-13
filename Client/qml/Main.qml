import QtQuick
import QtQuick.Controls.Material
import Client.ContextModel 1.0

Window {
    width: Geometry.window.width
    height: Geometry.window.height
    visible: true
    title: qsTr("Hello World")
    color: Styles.background

    Binding {
        target: Styles
        property: "dark"
        value: settingsVM.darkTheme
    }

    Binding {
        target: Geometry
        property: "userTextScale"
        value: settingsVM.textScale
    }

    Loader {
        id: pageLoager
        anchors.fill: parent
        source: appVM.currentPagePath
        Material.theme: settingsVM.darkTheme ? Material.Dark : Material.Light
    }
    Rectangle {
        id: errorToast
        visible: errorVM.message.length > 0
        opacity: errorVM.message.length > 0 ? 1 : 0
        z: 1000

        anchors.top: parent.top
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.topMargin: Geometry.toast.topMargin

        color: Styles.dangerColor
        radius: Geometry.toast.radius
        height: Geometry.toast.height
        width: errorText.implicitWidth + 2 * Geometry.toast.sidePadding

        Behavior on opacity {
            NumberAnimation {
                duration: Geometry.toast.fadeDuration
            }
        }

        Text {
            id: errorText
            anchors.centerIn: parent
            text: errorVM.message
            color: Styles.onPrimaryTextColor
            font.pixelSize: Geometry.toast.fontSize
        }

        Timer {
            running: errorVM.message.length > 0
            interval: Geometry.toast.displayDuration
            onTriggered: errorVM.clear()
        }
    }
}
