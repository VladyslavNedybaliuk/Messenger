import QtQuick 2.15
import Client.ContextModel 1.0

PageTemplate {
    id: root

    Column {
        id: mainLayout
        width: parent.width - 2 * Geometry.auth.sideMargin
        anchors.centerIn: parent
        spacing: Geometry.auth.spacing

        Column {
            width: parent.width
            spacing: Geometry.auth.headerSpacing

            Image {
                anchors.horizontalCenter: parent.horizontalCenter
                source: "/images/assets/logo.svg"
            }

            Item {
                height: Geometry.auth.logoGap
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Welcome back"
                font.pixelSize: Geometry.auth.titleFontSize
                font.weight: Font.Bold
                color: Styles.baseTextColor
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Sign in to continue to honeyMessenger"
                font.pixelSize: Geometry.auth.linkFontSize
                color: Styles.secondaryTextColor
            }
        }

        Column {
            id: formColumn
            width: parent.width
            spacing: Geometry.auth.formSpacing

            property alias login: loginField.text
            property alias password: passwordField.text

            InputField {
                id: loginField
                width: parent.width
                placeholderText: "Your login"
                iconText: "✉"
                inputMethodHints: Qt.ImhEmailCharactersOnly
                KeyNavigation.tab: passwordField
            }

            InputField {
                id: passwordField
                width: parent.width
                placeholderText: "Password"
                iconText: "🔒"
                echoMode: TextInput.Password
            }

            Item {
                width: parent.width
                height: forgotBtn.height

                Text {
                    id: forgotBtn
                    anchors.right: parent.right
                    text: "Forgot password?"
                    font.pixelSize: Geometry.auth.linkFontSize
                    font.weight: Font.Medium
                    color: Styles.inputField.colorPrimary

                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: appVM.setCurrentPage(
                                       ContextModel.FORGOT_PASSWORD_PAGE)
                    }
                }
            }

            PrimaryButton {
                text: "Sign in"
                onClicked: authVM.sendAuth(formColumn.login, formColumn.password)
            }
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: Geometry.auth.linksSpacing

            Text {
                text: "Don't have an account?"
                font.pixelSize: Geometry.auth.linkFontSize
                color: Styles.secondaryTextColor
                anchors.verticalCenter: parent.verticalCenter
            }

            Text {
                text: "Sign up"
                font.pixelSize: Geometry.auth.linkFontSize
                font.weight: Font.Medium
                color: Styles.inputField.colorPrimary
                anchors.verticalCenter: parent.verticalCenter

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: appVM.setCurrentPage(ContextModel.REGISTER_PAGE)
                }
            }
        }
    }
}
