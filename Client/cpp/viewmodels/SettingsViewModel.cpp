#include "SettingsViewModel.hpp"

#include <QtGlobal>

namespace {
constexpr auto kTextSizeKey = "ui/textSize";
constexpr auto kDarkKey = "ui/darkTheme";
constexpr auto kNotificationsKey = "ui/notifications";
}

SettingsViewModel::SettingsViewModel(QObject *parent)
    : QObject(parent)
{
    _textSize = qBound(int(kSmall), _settings.value(kTextSizeKey, kMedium).toInt(), int(kLarge));
    _darkTheme = _settings.value(kDarkKey, false).toBool();
    _notificationsEnabled = _settings.value(kNotificationsKey, true).toBool();
}

qreal SettingsViewModel::textScale() const
{
    switch (_textSize) {
    case kSmall:
        return 0.9;
    case kLarge:
        return 1.2;
    default:
        return 1.0;
    }
}

void SettingsViewModel::setTextSize(int size)
{
    size = qBound(int(kSmall), size, int(kLarge));
    if (size == _textSize)
        return;
    _textSize = size;
    _settings.setValue(kTextSizeKey, size);
    emit textSizeChanged();
}

void SettingsViewModel::setDarkTheme(bool dark)
{
    if (dark == _darkTheme)
        return;
    _darkTheme = dark;
    _settings.setValue(kDarkKey, dark);
    emit darkThemeChanged();
}

void SettingsViewModel::setNotificationsEnabled(bool enabled)
{
    if (enabled == _notificationsEnabled)
        return;
    _notificationsEnabled = enabled;
    _settings.setValue(kNotificationsKey, enabled);
    emit notificationsEnabledChanged();
}
