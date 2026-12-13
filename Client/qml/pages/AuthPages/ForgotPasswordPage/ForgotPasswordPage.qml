import QtQuick 2.15
import Client.ContextModel 1.0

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
                text: "Reset password"
                font.pixelSize: Geometry.auth.titleFontSize
                font.weight: Font.Bold
                color: Styles.baseTextColor
            }

            Text {
                anchors.horizontalCenter: parent.horizontalCenter
                text: "Enter your login, the recovery code and a new password"
                font.pixelSize: Geometry.auth.linkFontSize
                color: Styles.secondaryTextColor
                wrapMode: Text.WordWrap
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Column {
            id: formColumn
            width: parent.width
            spacing: Geometry.auth.formSpacing

            property string login: loginField.text
            property string code: codeField.text
            property string password: passwordField.text
            property string passwordConfirm: confirmField.text

            InputField {
                id: loginField
                width: parent.width
                placeholderText: "Your login"
                iconText: "👤"
                KeyNavigation.tab: codeField
            }

            InputField {
                id: codeField
                width: parent.width
                placeholderText: "Recovery code"
                iconText: "🔑"
                echoMode: TextInput.Password
                KeyNavigation.tab: passwordField
            }

            InputField {
                id: passwordField
                width: parent.width
                placeholderText: "New password"
                iconText: "🔒"
                echoMode: TextInput.Password
                KeyNavigation.tab: confirmField
            }

            InputField {
                id: confirmField
                width: parent.width
                placeholderText: "Confirm new password"
                iconText: "🔒"
                echoMode: TextInput.Password
            }

            Text {
                width: parent.width
                text: formColumn.password !== formColumn.passwordConfirm
                      ? "Passwords do not match" : "Password must be at least 6 characters"
                font.pixelSize: Geometry.auth.errorFontSize
                color: Styles.errorTextColor
                visible: formColumn.passwordConfirm.length > 0
                         && (formColumn.password !== formColumn.passwordConfirm
                             || formColumn.password.length < 6)
            }

            Item {
                height: Geometry.auth.submitGap
            }

            PrimaryButton {
                text: "Reset password"
                enabled: formColumn.login.length > 0 && formColumn.code.length > 0
                         && formColumn.password.length >= 6
                         && formColumn.password === formColumn.passwordConfirm
                onClicked: authVM.resetPassword(formColumn.login, formColumn.code, formColumn.password)
            }
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: Geometry.auth.linksSpacing

            Text {
                text: "Remember your password?"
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
