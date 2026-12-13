import QtQuick 2.15
import Client.ContextModel 1.0
import QtQuick.Dialogs

PageTemplate {
    id: root

    background: Rectangle {
        color: Styles.groupedBackground
    }

    readonly property var profile: sessionVM.profile
    readonly property string name: profile.name
    readonly property string login: profile.login
    readonly property string id: profile.id
    readonly property string about: profile.about ? profile.about : ""
    readonly property string birthday: profile.birthday ? profile.birthday : ""

    footer: Footer {
        width: root.width
        height: Geometry.footer.height
    }

    function initials(fullName) {
        return fullName.split(" ").filter(function (p) {
            return p.length > 0
        }).map(function (p) {
            return p.charAt(0)
        }).join("").slice(0, 2).toUpperCase()
    }

    function formatBirthday(iso) {
        if (!iso)
            return ""
        var p = iso.split("-")
        if (p.length !== 3)
            return ""
        return Qt.formatDate(new Date(p[0], p[1] - 1, p[2]), "d MMMM yyyy")
    }

    Flickable {
        id: flick
        anchors.fill: parent
        contentWidth: width
        contentHeight: content.height + 32
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        Column {
            id: content
            width: Math.min(root.width - 2 * root.Geometry.profile.sideMargin,
                            root.Geometry.profile.maxWidth)
            x: (root.width - width) / 2
            spacing: 0

            Column {
                width: parent.width
                topPadding: root.Geometry.profile.avatarTopMargin
                bottomPadding: 20
                spacing: 4

                Avatar {
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: root.Geometry.profile.avatarSize
                    height: width
                    source: profile.avatarUrl ? profile.avatarUrl : ""
                    name: root.initials(root.name)
                }

                Item {
                    width: 1
                    height: 12
                }

                Text {
                    width: parent.width
                    horizontalAlignment: Text.AlignHCenter
                    text: root.name
                    wrapMode: Text.Wrap
                    font.pixelSize: root.Geometry.profile.nameFontSize
                    font.weight: Font.DemiBold
                    color: Styles.baseTextColor
                }

                Text {
                    width: parent.width
                    horizontalAlignment: Text.AlignHCenter
                    text: "online"
                    font.pixelSize: root.Geometry.profile.statusFontSize
                    color: Styles.secondaryTextColor
                }
            }

            Row {
                id: actions
                width: parent.width
                spacing: root.Geometry.profile.actionSpacing
                readonly property real btnWidth: (width - 2 * spacing) / 3

                FileDialog {
                    id: avatarDialog
                    title: "Select photo"
                    nameFilters: ["Images (*.png *.jpg *.jpeg *.webp)"]
                    onAccepted: sessionVM.setAvatar(selectedFile)
                }

                ActionButton {
                    width: actions.btnWidth
                    icon: "📷"
                    label: "Set photo"
                    onClicked: avatarDialog.open()
                }
                ActionButton {
                    width: actions.btnWidth
                    icon: "\u270F\uFE0F"
                    label: "Edit"
                    onClicked: appVM.setCurrentPage(
                                   ContextModel.EDIT_PROFILE_PAGE)
                }
                ActionButton {
                    width: actions.btnWidth
                    icon: "⚙"
                    label: "Settings"
                    onClicked: appVM.setCurrentPage(ContextModel.SETTINGS_PAGE)
                }
            }

            Item {
                width: 1
                height: 12
            }

            Rectangle {
                width: parent.width
                height: infoColumn.height
                radius: root.Geometry.profile.cardRadius
                color: Styles.basePanelColor
                clip: true

                Column {
                    id: infoColumn
                    width: parent.width

                    Repeater {
                        model: [{
                                "value": root.login ? "@" + root.login : "",
                                "label": "Username"
                            }, {
                                "value": root.name,
                                "label": "Name"
                            }, {
                                "value": root.formatBirthday(root.birthday),
                                "label": "Birthday"
                            }, {
                                "value": root.about,
                                "label": "About"
                            }]

                        delegate: Item {
                            required property var modelData
                            required property int index

                            width: infoColumn.width
                            height: rowCol.height + 2 * root.Geometry.profile.rowPaddingV

                            Rectangle {
                                visible: index > 0
                                width: parent.width
                                height: root.Geometry.profile.borderWidth
                                color: Styles.borderColor
                            }

                            Column {
                                id: rowCol
                                x: root.Geometry.profile.rowPaddingH
                                y: root.Geometry.profile.rowPaddingV
                                width: parent.width - 2 * root.Geometry.profile.rowPaddingH
                                spacing: 2

                                Text {
                                    width: parent.width
                                    text: modelData.value.length > 0 ? modelData.value : "Not set"
                                    wrapMode: Text.Wrap
                                    font.pixelSize: root.Geometry.profile.valueFontSize
                                    color: Styles.baseTextColor
                                }
                                Text {
                                    text: modelData.label
                                    font.pixelSize: root.Geometry.profile.labelFontSize
                                    color: Styles.secondaryTextColor
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
