import QtQuick 2.15
import Client.ContextModel

PageTemplate {
    id: root

    Column {
        id: mainLayout
        width: parent.width - 2 * Geometry.auth.sideMargin
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.verticalCenter: parent.verticalCenter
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
                text: "Create an account"
                font.pixelSize: Geometry.auth.titleFontSize
                font.weight: Font.Bold
                color: Styles.baseTextColor
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Enter your name and create your account"
                font.pixelSize: Geometry.auth.linkFontSize
                color: Styles.secondaryTextColor
            }
        }

        Column {
            id: formColumn
            width: parent.width
            spacing: Geometry.auth.formSpacing

            property string name: nameField.text
            property string login: loginField.text
            property string password: passwordField.text
            property string passwordConfirm: confirmField.text

            InputField {
                id: nameField
                width: parent.width
                placeholderText: "Your name"
                iconText: "👤"
                KeyNavigation.tab: loginField
            }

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
                KeyNavigation.tab: confirmField
            }

            InputField {
                id: confirmField
                width: parent.width
                placeholderText: "Confirm password"
                iconText: "🔒"
                echoMode: TextInput.Password
            }

            Text {
                width: parent.width
                wrapMode: Text.WordWrap
                text: formColumn.login.length > 0 && formColumn.login.trim().length < 3
                      ? "Login must be at least 3 characters"
                      : formColumn.password.length > 0 && formColumn.password.length < 6
                        ? "Password must be at least 6 characters"
                        : "Passwords do not match"
                font.pixelSize: Geometry.auth.errorFontSize
                color: Styles.errorTextColor
                visible: (formColumn.login.length > 0 && formColumn.login.trim().length < 3)
                         || (formColumn.password.length > 0 && formColumn.password.length < 6)
                         || (formColumn.password.length > 0
                             && formColumn.passwordConfirm.length > 0
                             && formColumn.password !== formColumn.passwordConfirm)
            }

            Item {
                height: Geometry.auth.submitGap
            }

            PrimaryButton {
                text: "Sign up"
                enabled: formColumn.name.trim().length > 0 && formColumn.login.trim().length >= 3
                         && formColumn.password.length >= 6
                         && formColumn.password === formColumn.passwordConfirm
                onClicked: authVM.sendRegister(formColumn.name, formColumn.login, formColumn.password)
            }
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: Geometry.auth.linksSpacing

            Text {
                text: "Already have an account?"
                font.pixelSize: Geometry.auth.linkFontSize
                color: Styles.secondaryTextColor
                anchors.verticalCenter: parent.verticalCenter
            }

            Text {
                text: "Sign in"
                font.pixelSize: Geometry.auth.linkFontSize
                font.weight: Font.Medium
                color: Styles.inputField.colorPrimary
                anchors.verticalCenter: parent.verticalCenter

                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: appVM.setCurrentPage(ContextModel.LOGIN_PAGE)
                }
            }
        }
    }
}
