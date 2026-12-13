pragma Singleton

import QtQuick

QtObject {
    id: root

    property bool dark: false

    readonly property color background: dark ? "#17212b" : "#ffffff"
    readonly property color groupedBackground: dark ? "#0e1621" : "#f1f3f5"
    readonly property color basePanelColor: dark ? "#17212b" : "#ffffff"
    readonly property color baseTextColor: dark ? "#f5f5f5" : "#16191d"
    readonly property color secondaryTextColor: dark ? "#7f91a4" : "#707579"
    readonly property color activeTextColor: dark ? "#6ab3f3" : "#3390ec"
    readonly property color positiveColor: dark ? "#5cc15b" : "#4fae4e"
    readonly property color negativeColor: dark ? "#ec5f5b" : "#e53935"

    readonly property color secondaryBackground: dark ? "#242f3d" : "#f1f3f5"

    readonly property color pressedBackground: dark ? "#202b36" : "#e8ebee"
    readonly property color pressedOverlayColor: dark ? "#33ffffff" : "#1a000000"

    readonly property color borderColor: dark ? "#0e1621" : "#e6e9ec"

    readonly property color gradientStart: "#3a9bf2"
    readonly property color gradientEnd: "#2b83dc"

    readonly property color primaryColor: "#3390ec"

    readonly property color overlayColor: dark ? "#99000000" : "#66000000"

    readonly property color onPrimaryTextColor: "#ffffff"
    readonly property color dangerColor: dark ? "#ec5f5b" : "#e53935"
    readonly property color errorTextColor: dark ? "#ec5f5b" : "#e53935"
    readonly property color onlineColor: "#4dcd5e"

    readonly property color avatarTextColor: "#ffffff"
    readonly property color avatarPlaceholderColor: dark ? "#5b6b7b" : "#aab4be"
    readonly property color avatarIndicatorBorderColor: dark ? "#17212b" : "#ffffff"
    readonly property var avatarPalette: ["#e17076", "#eda86c", "#a695e7", "#7bc862", "#6ec9cb", "#65aadd", "#ee7aae"]

    readonly property QtObject chat: ChatColors {
        background: root.dark ? "#0e1621" : "#e4ebf1"
        headerBackground: root.dark ? "#17212b" : "#ffffff"
        headerBorder: root.dark ? "#0e1621" : "#e6e9ec"
        headerTitle: root.dark ? "#f5f5f5" : "#16191d"
        headerIcon: root.dark ? "#7f91a4" : "#707579"
        accent: root.dark ? "#6ab3f3" : "#3390ec"
        mutedText: root.dark ? "#7f91a4" : "#8d98a3"
        text: root.dark ? "#f5f5f5" : "#16191d"
        bodyText: root.dark ? "#f5f5f5" : "#16191d"
        dateBadge: root.dark ? "#66000000" : "#6b000000"
        dateBadgeText: root.dark ? "#ffffff" : "#ffffff"
        incomingBubble: root.dark ? "#182533" : "#ffffff"
        outgoingGradientStart: root.dark ? "#2f5f8a" : "#eeffde"
        outgoingGradientEnd: root.dark ? "#2b5278" : "#e3f8cb"
        outgoingText: root.dark ? "#ffffff" : "#16191d"
        outgoingMeta: root.dark ? "#8fb4da" : "#5ea152"
        failedStatus: root.dark ? "#ec5f5b" : "#e53935"
        composerBackground: root.dark ? "#17212b" : "#ffffff"
        composerField: root.dark ? "#242f3d" : "#f1f3f5"
        placeholder: root.dark ? "#6d7f8f" : "#9aa4ad"
        composerIcon: root.dark ? "#7f91a4" : "#8d98a3"
        quoteBackgroundIncoming: root.dark ? "#2a6ab3f3" : "#1a3390ec"
        quoteBackgroundOutgoing: root.dark ? "#33a9c8e8" : "#2a5ea152"
        quoteLineOutgoing: root.dark ? "#8fb4da" : "#5ea152"
        flash: root.dark ? "#556ab3f3" : "#553390ec"
        readStatus: root.dark ? "#6ab3f3" : "#3390ec"
        memberHover: root.dark ? "#202b36" : "#f1f3f5"
        ownerBadgeBackground: root.dark ? "#1f3a52" : "#e3f0fd"
        removeHover: root.dark ? "#3a2326" : "#fdecea"
        panelBackground: root.dark ? "#17212b" : "#ffffff"
        scrollButtonBackground: root.dark ? "#242f3d" : "#ffffff"
        scrollButtonIcon: root.dark ? "#7f91a4" : "#707579"
        menuBackground: root.dark ? "#1b2836" : "#ffffff"
        menuHover: root.dark ? "#202b36" : "#f1f3f5"
    }

    readonly property QtObject inputField: InputFieldColors {
        colorPrimary: root.primaryColor
        colorSecondary: root.secondaryBackground
        colorMuted: root.secondaryTextColor
        colorForeground: root.baseTextColor
    }
}
