pragma Singleton

import QtQuick

QtObject {
    id: root

    readonly property int sidePadding: 20
    readonly property int topPadding: 40
    readonly property int elementSpacing: 20
    readonly property int commonSpacing: 12

    property real userTextScale: 1.0

    readonly property QtObject fontSize: QtObject {
        readonly property real systemScale: Qt.application.font.pixelSize > 0
                                            ? Qt.application.font.pixelSize / 14 : 1
        readonly property real fontScale: systemScale * root.userTextScale
        readonly property int displayLarge: 57 * fontScale
        readonly property int headlineLarge: 32 * fontScale
        readonly property int titleLarge: 22 * fontScale
        readonly property int titleMedium: 18 * fontScale
        readonly property int bodyLarge: 16 * fontScale
        readonly property int bodyMedium: 14 * fontScale
        readonly property int labelLarge: 14 * fontScale
        readonly property int labelMedium: 12 * fontScale
        readonly property int labelSmall: 11 * fontScale
        readonly property int caption: 13 * fontScale
        readonly property int control: 15 * fontScale
        readonly property int headlineMedium: 28 * fontScale
    }

    readonly property QtObject footer: QtObject {
        readonly property int height: 80
        readonly property int contentHeight: 64
        readonly property int borderWidth: 1
        readonly property int itemSpacing: 4
        readonly property int iconFontSize: 22 * root.fontSize.fontScale
        readonly property int labelFontSize: root.fontSize.labelSmall
        readonly property real inactiveOpacity: 0.45
    }

    readonly property QtObject icon: QtObject {
        readonly property QtObject common: QtObject {
            readonly property int width: 20
            readonly property int height: 20
        }

        readonly property QtObject large: QtObject {
            readonly property int width: 40
            readonly property int height: 40
        }

    }

    readonly property QtObject panel: QtObject {
        readonly property int paddings: 16
        readonly property int radius: 12
        readonly property int spacing: root.commonSpacing
        readonly property int fontSize: root.fontSize.bodyLarge
        readonly property int secondaryFontSize: root.fontSize.labelSmall
        readonly property int additionLabelContentFontSize: root.fontSize.labelLarge
        readonly property real hoveredItemOpacity: 0.8
    }

    readonly property QtObject chatPage: QtObject {
        readonly property int borderWidth: root.chatList.borderWidth

        readonly property QtObject header: QtObject {
            readonly property int height: root.chatList.header.height
            readonly property int sidePadding: root.panel.paddings
            readonly property int spacing: root.commonSpacing
            readonly property int avatarSize: 44
            readonly property int backFontSize: root.fontSize.titleLarge
            readonly property int nameFontSize: root.fontSize.titleMedium
            readonly property int statusFontSize: root.fontSize.labelMedium
            readonly property int actionIconFontSize: root.icon.common.height
            readonly property real unavailableIconOpacity: 0.45
            readonly property int noticeTimeout: 2000
        }

        readonly property QtObject searchBar: QtObject {
            readonly property int height: 52
            readonly property int sidePadding: root.panel.paddings
            readonly property int spacing: 8
            readonly property int fieldHeight: 36
            readonly property int fieldRadius: 18
            readonly property int fieldSidePadding: 14
            readonly property int fontSize: root.fontSize.bodyMedium
            readonly property int closeFontSize: root.fontSize.bodyLarge
            readonly property int resultsMaxHeight: 300
            readonly property int resultHeight: 76
            readonly property int countHeight: 26
            readonly property int resultSpacing: 2
            readonly property int resultTitleFontSize: root.fontSize.bodyMedium
            readonly property int resultTextFontSize: root.fontSize.caption
        }

        readonly property QtObject replyBar: QtObject {
            readonly property int height: 52
            readonly property int sidePadding: root.panel.paddings
            readonly property int spacing: 10
            readonly property int lineWidth: 3
            readonly property int titleFontSize: root.fontSize.labelMedium
            readonly property int textFontSize: root.fontSize.caption
            readonly property int closeFontSize: root.fontSize.bodyLarge
            readonly property int closeTouchMargin: -8
        }

        readonly property QtObject quote: QtObject {
            readonly property int lineWidth: 3
            readonly property int padding: 6
            readonly property int radius: 6
            readonly property int titleFontSize: root.fontSize.labelMedium
            readonly property int textFontSize: root.fontSize.caption
            readonly property int maxLines: 2
        }

        readonly property QtObject emoji: QtObject {
            readonly property int panelHeight: 210
            readonly property int cellSize: 44
            readonly property int fontSize: 26
            readonly property int padding: 8
        }

        readonly property QtObject scrollButton: QtObject {
            readonly property int size: 40
            readonly property int margin: 16
            readonly property int fontSize: root.fontSize.bodyLarge
            readonly property real borderOpacity: 0.8
            readonly property int hideDistance: 96
        }

        readonly property int loadThreshold: 240
        readonly property int bottomSettleDelay: 80
        readonly property int bottomStickDuration: 400
        readonly property int flashDuration: 1400

        readonly property QtObject messageMenu: QtObject {
            readonly property int width: 170
            readonly property int itemHeight: 40
            readonly property int itemRadius: 8
            readonly property int itemFontSize: root.fontSize.bodyMedium
            readonly property int itemLeftPadding: 12
            readonly property int padding: 4
        }

        readonly property int backTouchMargin: -8

        readonly property QtObject messages: QtObject {
            readonly property int spacing: 14
            readonly property int margins: root.sidePadding
            readonly property real maxWidthRatio: 0.6
        }

        readonly property QtObject dateBadge: QtObject {
            readonly property int rowHeight: 34
            readonly property int height: 22
            readonly property int radius: 11
            readonly property int sidePadding: 10
            readonly property int fontSize: root.fontSize.labelMedium
        }

        readonly property QtObject systemBadge: QtObject {
            readonly property int rowSpacing: 6
            readonly property int vPadding: 4
            readonly property int sidePadding: 12
            readonly property real maxWidthRatio: 0.9
            readonly property int radius: 12
            readonly property int fontSize: root.fontSize.labelMedium
        }

        readonly property QtObject bubble: QtObject {
            readonly property int radius: 16
            readonly property int padding: 10
            readonly property int spacing: 4
            readonly property int senderFontSize: root.fontSize.labelMedium
            readonly property int textFontSize: root.fontSize.control
            readonly property int timeFontSize: root.fontSize.labelSmall
            readonly property real timeOpacity: 0.85
            readonly property real pendingStatusOpacity: 0.6
        }

        readonly property QtObject composer: QtObject {
            readonly property int height: 64
            readonly property int sidePadding: root.panel.paddings
            readonly property int spacing: 10
            readonly property int attachFontSize: root.fontSize.titleMedium
            readonly property int fieldHeight: 40
            readonly property int fieldRadius: 20
            readonly property int fieldSidePadding: 14
            readonly property int fontSize: root.fontSize.bodyMedium
            readonly property int toolsSpacing: 10
            readonly property int toolIconFontSize: root.fontSize.bodyLarge
            readonly property int emojiFontSize: root.fontSize.titleMedium
            readonly property int sendButtonSize: 40
            readonly property int sendButtonRadius: 20
            readonly property int sendIconFontSize: root.fontSize.bodyLarge
        }

        readonly property QtObject dialog: QtObject {
            readonly property int sideMargin: 40
            readonly property int maxWidth: 380
            readonly property int spacing: 10
            readonly property int addSpacing: 8
            readonly property int listMaxHeight: 260
            readonly property int rowHeight: 40
            readonly property int rowSpacing: 8
            readonly property int touchMargin: -6
            readonly property int captionFontSize: root.fontSize.caption
            readonly property int rowFontSize: root.fontSize.control
            readonly property int roleFontSize: root.fontSize.labelMedium
            readonly property int actionFontSize: root.fontSize.bodyMedium
            readonly property int groupAvatarSize: 72
            readonly property int descriptionFontSize: root.fontSize.control
            readonly property int descriptionFieldHeight: 110
            readonly property int roleButtonHeight: 24
            readonly property int roleButtonRadius: 12

            readonly property QtObject member: QtObject {
                readonly property int height: 56
                readonly property int avatarSize: 40
                readonly property int sidePadding: 10
                readonly property int spacing: 12
                readonly property int radius: 12
                readonly property int listSpacing: 4
                readonly property int nameFontSize: root.fontSize.control
                readonly property int subFontSize: root.fontSize.caption
                readonly property int badgeFontSize: 11 * root.fontSize.fontScale
                readonly property int badgeHPadding: 8
                readonly property int badgeVPadding: 3
                readonly property int removeSize: 28
                readonly property int actionHeight: 44
                readonly property int actionRadius: 10
            }
        }
    }

    readonly property QtObject chatList: QtObject {
        readonly property int topMargin: 48
        readonly property real pressedScale: 0.95
        readonly property int pressAnimationDuration: 80
        readonly property int borderWidth: 1

        readonly property QtObject header: QtObject {
            readonly property int height: 64
            readonly property int sidePadding: root.panel.paddings
            readonly property int fontSize: root.fontSize.titleLarge
            readonly property int buttonSpacing: 8
            readonly property int buttonSize: root.icon.large.width
            readonly property int buttonRadius: buttonSize / 2
            readonly property int newChatIconFontSize: root.icon.common.height
            readonly property int logoutIconFontSize: 18 * root.fontSize.fontScale
        }

        readonly property QtObject search: QtObject {
            readonly property int height: 44
            readonly property int sideMargin: root.panel.paddings
            readonly property int topMargin: root.commonSpacing
            readonly property int radius: root.panel.radius
            readonly property int iconLeftMargin: root.panel.paddings
            readonly property int iconFontSize: root.fontSize.bodyMedium
            readonly property real iconOpacity: 0.6
            readonly property int textLeftMargin: root.commonSpacing
            readonly property int textRightMargin: root.panel.paddings
            readonly property int fontSize: root.fontSize.bodyMedium
        }

        readonly property QtObject list: QtObject {
            readonly property int sideMargin: 8
            readonly property int topMargin: root.commonSpacing
        }

        readonly property QtObject item: QtObject {
            readonly property int paddings: root.commonSpacing
            readonly property int avatarSize: 56
            readonly property int avatarRadius: avatarSize / 2
            readonly property int avatarFontSize: root.fontSize.titleMedium
            readonly property int height: avatarSize + 2 * paddings + root.chatList.borderWidth

            readonly property int nameFontSize: root.fontSize.bodyLarge
            readonly property int nameTopMargin: 15
            readonly property int nameRightMargin: 8
            readonly property int textLeftMargin: root.commonSpacing

            readonly property int messageFontSize: root.fontSize.bodyMedium
            readonly property int messageTopMargin: 2

            readonly property int metaTopMargin: 17
            readonly property int metaSpacing: 6
            readonly property int timeFontSize: root.fontSize.labelMedium
            readonly property int pinFontSize: root.fontSize.labelSmall
            readonly property real pinOpacity: 0.6

            readonly property int badgeSize: 22
            readonly property int badgeSidePadding: 7
            readonly property int badgeGap: 8
            readonly property int badgeTopMargin: 6
            readonly property int badgeFontSize: root.fontSize.labelMedium
        }

        readonly property QtObject emptyState: QtObject {
            readonly property int spacing: 16
            readonly property int fontSize: root.fontSize.bodyMedium
            readonly property int touchMargin: -8
        }

        readonly property QtObject menu: QtObject {
            readonly property int width: 180
            readonly property int padding: 6
            readonly property int radius: root.panel.radius
            readonly property int itemHeight: 40
            readonly property int itemRadius: 8
            readonly property int itemLeftPadding: 8
            readonly property int itemFontSize: root.fontSize.bodyMedium
        }

        readonly property QtObject dialog: QtObject {
            readonly property int maxWidth: 360
            readonly property int sideMargin: 24
            readonly property int radius: 16
            readonly property int spacing: root.commonSpacing

            readonly property int titleFontSize: root.fontSize.titleMedium
            readonly property int headerSidePadding: 24
            readonly property int headerTopPadding: 20
            readonly property int headerBottomPadding: 4
            readonly property int descriptionFontSize: root.fontSize.bodyMedium

            readonly property int buttonHeight: 40
            readonly property int buttonRadius: 10
            readonly property int buttonFontSize: root.fontSize.bodyMedium

            readonly property int fieldHeight: 48
            readonly property int fieldRadius: root.panel.radius
            readonly property int fieldSidePadding: root.panel.paddings
            readonly property int fieldFontSize: 15 * root.fontSize.fontScale
            readonly property int fieldFocusBorderWidth: 2
            readonly property int contactRowHeight: 44
            readonly property int checkSize: 20
            readonly property int checkRadius: 6
            readonly property int checkBorderWidth: 2
            readonly property int checkFontSize: 14
        }
    }
    readonly property QtObject profile: QtObject {
        readonly property int topMargin: root.chatList.topMargin
        readonly property int borderWidth: root.chatList.borderWidth
        readonly property real pressedScale: root.chatList.pressedScale
        readonly property int pressAnimationDuration: root.chatList.pressAnimationDuration

        readonly property int maxWidth: 480
        readonly property int sideMargin: root.panel.paddings

        readonly property int headerHeight: root.chatList.header.height
        readonly property int headerSidePadding: root.panel.paddings
        readonly property int headerFontSize: root.fontSize.titleLarge

        readonly property int avatarSize: 112
        readonly property int avatarFontSize: 44 * root.fontSize.fontScale
        readonly property int avatarTopMargin: 24
        readonly property int nameFontSize: 24 * root.fontSize.fontScale
        readonly property int statusFontSize: root.fontSize.bodyMedium

        readonly property int actionHeight: 76
        readonly property int actionSpacing: 8
        readonly property int actionRadius: 16
        readonly property int actionIconFontSize: root.icon.common.height
        readonly property int actionFontSize: root.fontSize.labelMedium

        readonly property int cardRadius: 16
        readonly property int cardPadding: root.panel.paddings
        readonly property int rowPaddingH: 20
        readonly property int rowPaddingV: root.commonSpacing
        readonly property int valueFontSize: root.fontSize.bodyLarge
        readonly property int labelFontSize: root.fontSize.labelLarge

        readonly property int fieldHeight: 44
        readonly property int fieldRadius: root.panel.radius
        readonly property int fieldFontSize: root.fontSize.bodyLarge
        readonly property int fieldSidePadding: root.commonSpacing
        readonly property int fieldFocusBorderWidth: 2
        readonly property int formSpacing: 16

        readonly property int buttonHeight: 44
        readonly property int buttonRadius: root.chatList.dialog.buttonRadius + 2
        readonly property int buttonFontSize: root.fontSize.bodyMedium
    }

    readonly property QtObject settingsPage: QtObject {
        readonly property int sideMargin: root.panel.paddings
        readonly property int sectionSpacing: root.panel.paddings
        readonly property int cardRadius: 16
        readonly property int profileRowHeight: 80
        readonly property int avatarSize: 56
        readonly property int rowSpacing: root.commonSpacing
        readonly property int nameFontSize: root.fontSize.bodyLarge
        readonly property int loginFontSize: root.fontSize.bodyMedium
        readonly property int actionRowHeight: 52
        readonly property int actionFontSize: root.fontSize.bodyLarge
        readonly property int textSpacing: 2
        readonly property int bottomPadding: 24
        readonly property int sectionLabelFontSize: root.fontSize.caption
        readonly property int sectionLabelSideMargin: 4
        readonly property int cardPadding: 16
        readonly property int cardSpacing: 12
        readonly property int rowFontSize: root.fontSize.control
        readonly property int segmentHeight: 36
        readonly property int segmentRadius: 10
        readonly property int segmentFontSize: root.fontSize.bodyMedium
        readonly property int segmentSpacing: 4
    }

    readonly property QtObject userInfo: QtObject {
        readonly property int avatarSize: 96
        readonly property int spacing: root.panel.paddings
        readonly property int rowSpacing: 2
        readonly property int nameFontSize: root.fontSize.headlineMedium
        readonly property int statusFontSize: root.fontSize.caption
        readonly property int labelFontSize: root.fontSize.caption
        readonly property int valueFontSize: root.fontSize.control
    }

    readonly property QtObject window: QtObject {
        readonly property int width: 411
        readonly property int height: 900
    }

    readonly property QtObject toast: QtObject {
        readonly property int topMargin: 16
        readonly property int height: 40
        readonly property int radius: 8
        readonly property int sidePadding: 16
        readonly property int fontSize: root.fontSize.bodyMedium
        readonly property int fadeDuration: 200
        readonly property int displayDuration: 4000
    }

    readonly property QtObject avatar: QtObject {
        readonly property real fontRatio: 0.4
        readonly property int indicatorMinSize: 8
        readonly property real indicatorSizeRatio: 0.28
        readonly property int indicatorMinBorder: 2
        readonly property real indicatorBorderRatio: 0.18
        readonly property real indicatorOffsetRatio: 0.1
    }

    readonly property QtObject inputField: QtObject {
        readonly property int height: 56
        readonly property int radius: 16
        readonly property int focusBorderWidth: 2
        readonly property int focusAnimationDuration: 120
        readonly property int iconLeftMargin: root.panel.paddings
        readonly property int iconFontSize: root.fontSize.titleMedium
        readonly property int textLeftMargin: 8
        readonly property int textRightMargin: root.panel.paddings
        readonly property int fontSize: root.fontSize.control
    }

    readonly property QtObject auth: QtObject {
        readonly property int sideMargin: root.sidePadding
        readonly property int spacing: 40
        readonly property int headerSpacing: 6
        readonly property int logoGap: 14
        readonly property int formSpacing: 12
        readonly property int submitGap: 4
        readonly property int linksSpacing: 4
        readonly property int titleFontSize: root.fontSize.headlineMedium
        readonly property int subtitleFontSize: root.fontSize.caption
        readonly property int linkFontSize: root.fontSize.caption
        readonly property int errorFontSize: root.fontSize.labelMedium

        readonly property QtObject button: QtObject {
            readonly property int height: 56
            readonly property int radius: 16
            readonly property int fontSize: root.fontSize.control
            readonly property real pressedScale: 0.98
            readonly property int pressDuration: 80
            readonly property real disabledOpacity: 0.5
            readonly property int fadeDuration: 150
        }
    }

    readonly property QtObject searchPage: QtObject {
        readonly property int sideMargin: root.commonSpacing
        readonly property int topMargin: root.commonSpacing
        readonly property int spacing: 8
        readonly property int touchMargin: -8
        readonly property int backFontSize: root.fontSize.titleLarge

        readonly property int fieldHeight: 48
        readonly property int fieldFontSize: root.fontSize.bodyLarge
        readonly property int iconLeftMargin: root.panel.paddings
        readonly property int textLeftMargin: 10
        readonly property int clearRightMargin: 4

        readonly property int recentHeight: 110
        readonly property int recentSideMargin: root.panel.paddings
        readonly property int recentSpacing: 16
        readonly property int recentItemWidth: 80
        readonly property int recentAvatarSize: 64
        readonly property int recentItemSpacing: 8
        readonly property int recentNameFontSize: root.fontSize.bodyMedium

        readonly property int sectionHeight: 40
        readonly property int sectionSidePadding: root.sidePadding
        readonly property int sectionFontSize: root.fontSize.bodyMedium

        readonly property int rowHeight: 78
        readonly property int rowSideMargin: root.panel.paddings
        readonly property int rowSpacing: root.commonSpacing
        readonly property int rowAvatarSize: 56
        readonly property int rowTextSpacing: 4
        readonly property int rowNameFontSize: root.fontSize.bodyLarge
        readonly property int rowSubtitleFontSize: root.fontSize.bodyMedium
        readonly property int separatorHeight: 1
        readonly property real separatorOpacity: 0.6

        readonly property int messageRowHeight: 80
        readonly property int messageAvatarSize: 44
        readonly property int messageTimeFontSize: root.fontSize.caption
        readonly property int countBadgeSpacing: 8
        readonly property int countBadgeHPadding: 8
        readonly property int countBadgeVPadding: 1
        readonly property int countBadgeFontSize: root.fontSize.caption
        readonly property int messageRowSpacing: 3
        readonly property int messageTextFontSize: root.fontSize.bodyMedium

        readonly property int emptySpacing: root.commonSpacing
        readonly property int emptyIconFontSize: 32 * root.fontSize.fontScale
        readonly property real emptyIconOpacity: 0.6
        readonly property int emptyFontSize: root.fontSize.bodyMedium
    }

    readonly property QtObject editProfile: QtObject {
        readonly property int headerHeight: 56
        readonly property int headerFontSize: root.fontSize.titleMedium
        readonly property int headerButtonSize: 40
        readonly property int headerButtonMargin: 8
        readonly property int busySize: 24
        readonly property real disabledOpacity: 0.35
        readonly property real hoverOpacity: 0.7
        readonly property int hoverAnimationDuration: 120

        readonly property int maxWidth: 448
        readonly property int sideMargin: root.panel.paddings
        readonly property int formSpacing: 12
        readonly property int bottomMargin: 40

        readonly property int cardRadius: 16
        readonly property int cardPadding: root.panel.paddings
        readonly property int cardSpacing: 8
        readonly property int fieldHeight: 44
        readonly property int fieldFontSize: root.fontSize.bodyLarge
        readonly property int titleFontSize: root.fontSize.bodyMedium
        readonly property int captionFontSize: root.fontSize.bodyMedium
        readonly property int iconSize: 20
        readonly property int iconColumnWidth: 24
        readonly property int rowSpacing: 12
        readonly property int aboutMinHeight: 48
        readonly property int aboutTopPadding: 8
        readonly property int errorSideMargin: 8
    }
}
