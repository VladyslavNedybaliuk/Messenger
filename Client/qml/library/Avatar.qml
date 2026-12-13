import QtQuick
import QtQuick.Effects

Item {
    property alias source: photo.source
    property string name: ""
    property bool online: false
    property color indicatorBorderColor: Styles.avatarIndicatorBorderColor

    function placeholderColor(value) {
        if (value.length === 0)
            return Styles.avatarPlaceholderColor
        var h = 0
        for (var i = 0; i < value.length; i++)
            h = (h * 31 + value.charCodeAt(i)) % 100000
        return Styles.avatarPalette[h % Styles.avatarPalette.length]
    }

    function initials(value) {
        return value.split(" ").filter(function (p) {
            return p.length > 0
        }).map(function (p) {
            return p.charAt(0)
        }).join("").slice(0, 2).toUpperCase()
    }

    Rectangle {
        visible: photo.status !== Image.Ready
        anchors.fill: parent
        radius: width / 2
        color: placeholderColor(name)

        Text {
            id: text
            anchors.centerIn: parent
            text: initials(name)
            font.pixelSize: Math.round(parent.width * Geometry.avatar.fontRatio)
            font.weight: Font.DemiBold
            color: Styles.avatarTextColor
        }
    }

    Image {
        id: photo
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
        sourceSize: Qt.size(width * 2, height * 2)
        asynchronous: true
        cache: false
        mipmap: true
        layer.enabled: true
        layer.smooth: true
        layer.effect: MultiEffect {
            maskEnabled: true
            maskSource: maskItem
            maskThresholdMin: 0.5
            maskSpreadAtMin: 1.0
        }
    }

    Rectangle {
        id: maskItem
        anchors.fill: parent
        radius: width / 2
        layer.enabled: true
        layer.smooth: true
        visible: false
    }

    Rectangle {
        id: onlineDot
        visible: online
        width: Math.max(Geometry.avatar.indicatorMinSize, parent.width * Geometry.avatar.indicatorSizeRatio)
        height: width
        radius: width / 2
        color: Styles.onlineColor
        border.width: Math.max(Geometry.avatar.indicatorMinBorder, width * Geometry.avatar.indicatorBorderRatio)
        border.color: indicatorBorderColor

        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.rightMargin: -width * Geometry.avatar.indicatorOffsetRatio
        anchors.bottomMargin: -width * Geometry.avatar.indicatorOffsetRatio
    }
}
