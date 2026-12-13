#pragma once

#include <QObject>
#include <QSettings>
#include <QString>

class SettingsViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int textSize READ textSize WRITE setTextSize NOTIFY textSizeChanged)
    Q_PROPERTY(qreal textScale READ textScale NOTIFY textSizeChanged)
    Q_PROPERTY(bool darkTheme READ darkTheme WRITE setDarkTheme NOTIFY darkThemeChanged)
    Q_PROPERTY(bool notificationsEnabled READ notificationsEnabled WRITE setNotificationsEnabled NOTIFY
                   notificationsEnabledChanged)

public:
    static constexpr int kSmall = 0;
    static constexpr int kMedium = 1;
    static constexpr int kLarge = 2;

    explicit SettingsViewModel(QObject *parent = nullptr);

    int textSize() const { return _textSize; }
    qreal textScale() const;
    bool darkTheme() const { return _darkTheme; }
    bool notificationsEnabled() const { return _notificationsEnabled; }

    void setTextSize(int size);
    void setDarkTheme(bool dark);
    void setNotificationsEnabled(bool enabled);

signals:
    void textSizeChanged();
    void darkThemeChanged();
    void notificationsEnabledChanged();

private:
    QSettings _settings;
    int _textSize = kMedium;
    bool _darkTheme = false;
    bool _notificationsEnabled = true;
};
