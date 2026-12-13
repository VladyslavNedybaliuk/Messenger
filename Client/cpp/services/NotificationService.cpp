#include "NotificationService.hpp"

#include "../models/ChatModel.hpp"
#include "../models/ContextModel.hpp"
#include "../viewmodels/AppViewModel.hpp"
#include "../viewmodels/SettingsViewModel.hpp"

#include <QGuiApplication>
#include <QIcon>
#include <QPainter>
#include <QPixmap>

namespace {
constexpr int kMaxBodyLength = 140;
constexpr int kShowDurationMs = 5000;
}

NotificationService::NotificationService(ChatModel *chatModel,
                                         SettingsViewModel *settings,
                                         AppViewModel *appViewModel,
                                         QObject *parent)
    : QObject(parent)
    , _chatModel(chatModel)
    , _settings(settings)
    , _appViewModel(appViewModel)
{
    if (!QSystemTrayIcon::isSystemTrayAvailable())
        return;

    _tray.setIcon(makeIcon());
    _tray.setToolTip(QStringLiteral("Messenger"));
    _tray.show();

    connect(&_tray, &QSystemTrayIcon::messageClicked, this, [this] {
        if (_lastChatId >= 0)
            emit chatActivated(_lastChatId);
    });
}

QIcon NotificationService::makeIcon()
{
    constexpr int kSize = 64;
    QPixmap pixmap(kSize, kSize);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0x33, 0x90, 0xec));
    painter.drawEllipse(2, 2, kSize - 4, kSize - 4);
    painter.setPen(Qt::white);
    QFont font = painter.font();
    font.setPixelSize(36);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRect(0, 0, kSize, kSize), Qt::AlignCenter, QStringLiteral("M"));
    painter.end();

    return QIcon(pixmap);
}

bool NotificationService::chatIsVisible(int chatId, int senderId) const
{
    if (QGuiApplication::applicationState() != Qt::ApplicationActive
        || _appViewModel->currentPage() != ContextModel::CHAT_PAGE)
        return false;

    const CurrentChat current = _chatModel->currentChat();
    if (current.id == chatId)
        return true;
    return !current.isGroup && current.id < 0 && current.user.id == senderId;
}

void NotificationService::onIncomingMessage(int chatId, int senderId, const QString &content)
{
    if (!_tray.isVisible() || !_settings->notificationsEnabled() || content.isEmpty())
        return;
    if (chatIsVisible(chatId, senderId))
        return;

    const auto chat = _chatModel->findById(chatId);
    const QString sender = _chatModel->senderName(senderId);

    QString title = chat ? chat->name : sender;
    if (title.isEmpty())
        title = QStringLiteral("New message");

    QString body = content.simplified();
    if (body.size() > kMaxBodyLength)
        body = body.left(kMaxBodyLength - 1) + QChar(0x2026);
    if (chat && chat->type == Chat::Type::Group && !sender.isEmpty())
        body = sender.section(' ', 0, 0) + QStringLiteral(": ") + body;

    _lastChatId = chatId;
    _tray.showMessage(title, body, _tray.icon(), kShowDurationMs);
}
