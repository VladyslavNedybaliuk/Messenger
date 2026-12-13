import QtQuick
import QtQuick.Controls
import Client.ContextModel 1.0

PageTemplate {
    id: root

    background: Rectangle {
        color: Styles.groupedBackground
    }

    readonly property int aboutMax: 200

    property bool saving: false
    property string error: ""
    property var original: ({})
    readonly property var current: readForm()
    readonly property bool dirty: JSON.stringify(
                                      current) !== JSON.stringify(original)

    onCurrentChanged: error = ""

    Component.onCompleted: load()

    Connections {
        target: sessionVM
        function onUserInfoChanged() {
            if (!root.dirty)
                root.load()
        }
    }

    component FlatField: TextField {
        height: Geometry.editProfile.fieldHeight
        font.pixelSize: Geometry.editProfile.fieldFontSize
        color: Styles.baseTextColor
        placeholderTextColor: Styles.secondaryTextColor
        leftPadding: 0
        rightPadding: 0
        verticalAlignment: TextInput.AlignVCenter
        selectByMouse: true
        enabled: !root.saving
        background: Item {}
    }

    component Divider: Rectangle {
        width: parent.width
        height: 1
        color: Styles.borderColor
    }

    component Panel: Rectangle {
        radius: Geometry.editProfile.cardRadius
        color: Styles.basePanelColor
    }

    component Card: Panel {
        default property alias content: column.data
        width: parent.width
        height: column.height + 2 * Geometry.editProfile.cardPadding

        Column {
            id: column
            x: Geometry.editProfile.cardPadding
            y: Geometry.editProfile.cardPadding
            width: parent.width - 2 * Geometry.editProfile.cardPadding
            spacing: Geometry.editProfile.cardSpacing
        }
    }

    component CardTitle: Text {
        font.pixelSize: Geometry.editProfile.titleFontSize
        font.weight: Font.Medium
        color: Styles.primaryColor
    }

    component Caption: Text {
        font.pixelSize: Geometry.editProfile.captionFontSize
        color: Styles.secondaryTextColor
    }

    component InfoRow: Row {
        property string icon
        property string caption
        property real iconSize: Geometry.editProfile.iconSize
        property color iconColor: Styles.secondaryTextColor
        property alias text: field.text
        property alias placeholderText: field.placeholderText
        property alias inputMask: field.inputMask
        property alias inputMethodHints: field.inputMethodHints

        width: parent.width
        spacing: Geometry.editProfile.rowSpacing

        Text {
            width: Geometry.editProfile.iconColumnWidth
            height: Geometry.editProfile.fieldHeight
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            text: icon
            font.pixelSize: iconSize
            color: iconColor
        }
        Column {
            width: parent.width - Geometry.editProfile.iconColumnWidth - parent.spacing

            FlatField {
                id: field
                width: parent.width
            }
            Caption {
                text: caption
            }
        }
    }

    component HeaderButton: ToolButton {
        id: control
        property string kind: "back"
        property color iconColor: Styles.baseTextColor
        property bool showIcon: true

        anchors.verticalCenter: parent.verticalCenter
        width: Geometry.editProfile.headerButtonSize
        height: Geometry.editProfile.headerButtonSize

        background: Rectangle {
            radius: width / 2
            color: Styles.secondaryBackground
            opacity: control.pressed ? 1.0 : (control.hovered ? Geometry.editProfile.hoverOpacity : 0.0)
            Behavior on opacity {
                NumberAnimation {
                    duration: Geometry.editProfile.hoverAnimationDuration
                }
            }
        }

        contentItem: Canvas {
            id: canvas
            visible: control.showIcon
            onPaint: {
                const ctx = getContext("2d")
                ctx.reset()
                ctx.translate((width - 24) / 2, (height - 24) / 2)
                ctx.strokeStyle = control.iconColor
                ctx.lineWidth = 2.5
                ctx.lineCap = "round"
                ctx.lineJoin = "round"
                ctx.beginPath()
                if (control.kind === "back") {
                    ctx.moveTo(19, 12)
                    ctx.lineTo(5, 12)
                    ctx.moveTo(12, 19)
                    ctx.lineTo(5, 12)
                    ctx.lineTo(12, 5)
                } else {
                    ctx.moveTo(5, 12.5)
                    ctx.lineTo(10, 17.5)
                    ctx.lineTo(19, 7.5)
                }
                ctx.stroke()
            }
            Connections {
                target: control
                function onIconColorChanged() {
                    canvas.requestPaint()
                }
            }
        }
    }

    header: Rectangle {
        height: Geometry.editProfile.headerHeight
        color: Styles.background

        HeaderButton {
            anchors.left: parent.left
            anchors.leftMargin: Geometry.editProfile.headerButtonMargin
            kind: "back"
            enabled: !root.saving
            onClicked: root.goBack()
        }

        Text {
            anchors.centerIn: parent
            text: "Account"
            font.pixelSize: Geometry.editProfile.headerFontSize
            font.weight: Font.DemiBold
            color: Styles.baseTextColor
        }

        HeaderButton {
            anchors.right: parent.right
            anchors.rightMargin: Geometry.editProfile.headerButtonMargin
            kind: "check"
            iconColor: Styles.primaryColor
            showIcon: !root.saving
            enabled: root.dirty && !root.saving
            opacity: enabled || root.saving ? 1.0 : Geometry.editProfile.disabledOpacity
            onClicked: root.save()

            BusyIndicator {
                anchors.centerIn: parent
                width: Geometry.editProfile.busySize
                height: Geometry.editProfile.busySize
                running: root.saving
                visible: root.saving
            }
        }
    }

    Flickable {
        anchors.fill: parent
        contentWidth: width
        contentHeight: form.height + Geometry.editProfile.bottomMargin
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: form
            width: Math.min(root.width - 2 * Geometry.editProfile.sideMargin, Geometry.editProfile.maxWidth)
            x: (root.width - width) / 2
            spacing: Geometry.editProfile.formSpacing

            Card {
                FlatField {
                    id: nameField
                    width: parent.width
                    placeholderText: "Your name"
                    onAccepted: aboutField.forceActiveFocus()
                }
            }

            Column {
                width: parent.width
                spacing: Geometry.editProfile.cardSpacing

                Panel {
                    width: parent.width
                    height: Math.max(aboutField.contentHeight, Geometry.editProfile.aboutMinHeight) + 2 * Geometry.editProfile.cardPadding

                    Row {
                        x: Geometry.editProfile.cardPadding
                        y: Geometry.editProfile.cardPadding
                        width: parent.width - 2 * Geometry.editProfile.cardPadding
                        spacing: Geometry.editProfile.rowSpacing

                        TextArea {
                            id: aboutField
                            width: parent.width - counter.width - parent.spacing
                            padding: 0
                            topPadding: Geometry.editProfile.aboutTopPadding
                            font.pixelSize: Geometry.editProfile.fieldFontSize
                            color: Styles.baseTextColor
                            placeholderText: "About"
                            placeholderTextColor: Styles.secondaryTextColor
                            wrapMode: TextEdit.Wrap
                            enabled: !root.saving
                            background: Item {}
                            onTextChanged: {
                                if (length > root.aboutMax)
                                    remove(root.aboutMax, length)
                            }
                        }
                        Text {
                            id: counter
                            topPadding: Geometry.editProfile.aboutTopPadding
                            text: root.aboutMax - aboutField.length
                            font.pixelSize: Geometry.editProfile.captionFontSize
                            color: Styles.secondaryTextColor
                        }
                    }
                }

                Caption {
                    x: Geometry.editProfile.cardPadding
                    text: "Write a few words about yourself."
                }
            }

            Card {
                CardTitle {
                    text: "Your info"
                }

                InfoRow {
                    id: usernameField
                    icon: "@"
                    caption: "Username"
                    inputMethodHints: Qt.ImhNoAutoUppercase | Qt.ImhNoPredictiveText
                }

                Divider {}

                InfoRow {
                    id: birthdayField
                    icon: "🎂"
                    iconSize: 18
                    iconColor: Styles.primaryColor
                    caption: "Birthday"
                    placeholderText: "YYYY-MM-DD"
                    inputMethodHints: Qt.ImhDigitsOnly
                    inputMask: "9999-99-99;_"
                }
            }

            Text {
                visible: root.error.length > 0
                x: Geometry.editProfile.errorSideMargin
                width: parent.width - 2 * Geometry.editProfile.errorSideMargin
                text: root.error
                wrapMode: Text.Wrap
                font.pixelSize: Geometry.editProfile.captionFontSize
                color: Styles.negativeColor
            }
        }
    }

    function goBack() {
        appVM.setCurrentPage(ContextModel.PROFILE_PAGE)
    }

    function readForm() {
        const birthday = birthdayField.text
        return {
            "name": nameField.text.trim(),
            "username": usernameField.text.trim(),
            "about": aboutField.text.trim(),
            "birthday": birthday === "--" ? "" : birthday
        }
    }

    function load() {
        const p = sessionVM.profile
        nameField.text = p.name || ""
        usernameField.text = p.login || ""
        aboutField.text = p.about || ""
        birthdayField.text = p.birthday || ""
        original = readForm()
    }

    function isValidBirthday(s) {
        if (s === "")
            return true
        const m = /^(\d{4})-(\d{2})-(\d{2})$/.exec(s)
        if (!m)
            return false
        const y = Number(m[1]), mo = Number(m[2]), d = Number(m[3])
        const date = new Date(y, mo - 1, d)
        return y >= 1900 && date.getFullYear() === y
                && date.getMonth() === mo - 1
                && date.getDate() === d && date <= new Date()
    }

    function save() {
        if (!dirty || saving)
            return

        const form = readForm()
        if (form.name.length === 0) {
            error = "Name can't be empty"
            return
        }
        if (!isValidBirthday(form.birthday)) {
            error = "Enter a valid birthday (YYYY-MM-DD)"
            return
        }

        sessionVM.updateProfile(form.birthday, form.about)
        goBack()
    }
}
