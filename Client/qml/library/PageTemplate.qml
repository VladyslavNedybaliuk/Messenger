import QtQuick 2.15
import QtQuick.Controls 2.15

Page {
    id: root
    property Component bodyItem

    background: Rectangle {
        id: background
        anchors.fill: parent

        color: Styles.background
    }

    Flickable {
        id: bodyFlicker
        clip: true
        anchors.fill: root.contentItem

        contentWidth: width
        contentHeight: bodyLoader.item ? bodyLoader.item.implicitHeight : height

        flickableDirection: Flickable.VerticalFlick
        boundsBehavior: Flickable.StopAtBounds

        Loader {
            id: bodyLoader
            sourceComponent: root.bodyItem
        }
    }
}
