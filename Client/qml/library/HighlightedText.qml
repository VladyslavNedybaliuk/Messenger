import QtQuick

Text {
    id: root

    property string snippet: ""
    property string prefix: ""
    property color highlightColor: Styles.primaryColor
    property color prefixColor: Styles.secondaryTextColor

    function escapeHtml(value) {
        return value.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;")
    }

    textFormat: Text.RichText
    wrapMode: Text.Wrap
    elide: Text.ElideRight
    maximumLineCount: 2
    text: (prefix.length > 0 ? "<font color='" + prefixColor + "'>" + escapeHtml(prefix) + "</font> " : "")
          + snippet.split("\u0001").join("<font color='" + highlightColor + "'><b>").split("\u0002").join("</b></font>")
}
