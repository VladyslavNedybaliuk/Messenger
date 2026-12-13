#pragma once

#include <QObject>
#include <QSystemTrayIcon>

class AppViewModel;
class ChatModel;
class SettingsViewModel;

class NotificationService : public QObject
{
    Q_OBJECT

public:
    NotificationService(ChatModel *chatModel,
                        SettingsViewModel *settings,
                        AppViewModel *appViewModel,
                        QObject *parent = nullptr);

public slots:
    void onIncomingMessage(int chatId, int senderId, const QString &content);

signals:
    void chatActivated(int chatId);

private:
    bool chatIsVisible(int chatId, int senderId) const;
    static QIcon makeIcon();

    ChatModel *_chatModel;
    SettingsViewModel *_settings;
    AppViewModel *_appViewModel;
    QSystemTrayIcon _tray;
    int _lastChatId = -1;
};
