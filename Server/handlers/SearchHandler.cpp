#include "SearchHandler.hpp"
#include "../models/SearchRanker.hpp"
#include "ResponseBuilder.hpp"
#include "SearchItem.hpp"

SearchHandler::SearchHandler(ChatService *chatService, UserService *userService)
    : _chatService(chatService)
    , _userService(userService)
{}

HandlerResult SearchHandler::handle(const QByteArray &payload, int userId)
{
    QDataStream in(payload);

    quint8 rawAction;
    in >> rawAction;

    Action action = static_cast<Action>(rawAction);

    switch (action) {
    case Action::Search: {
        QString raw;
        in >> raw;
        qDebug() << "SearchHandler:" << raw;

        QString query = raw.trimmed().toCaseFolded();
        if (query.startsWith('@'))
            query.remove(0, 1);

        constexpr int kMaxResults = 30;

        if (query.isEmpty())
            return ResponseBuilder::success(MessageType::Search,
                                            Action::Success,
                                            QList<SearchItem>());

        struct Scored
        {
            int score;
            SearchItem item;
        };
        QList<Scored> scored;

        for (const User &u : _userService->search(query, userId)) {
            const int s = SearchRanker::score(query, u.name, u.login);
            if (s > 0) {
                SearchItem it;
                it.kind = SearchItem::UserKind;
                it.user = u;
                scored.append({s, it});
            }
        }

        for (const Chat &c : _chatService->search(query, userId)) {
            const int s = SearchRanker::score(query, c.name);
            if (s > 0) {
                SearchItem it;
                it.kind = SearchItem::ChatKind;
                it.chat = c;
                scored.append({s, it});
            }
        }

        std::stable_sort(scored.begin(), scored.end(), [](const Scored &a, const Scored &b) {
            return a.score > b.score;
        });

        QList<SearchItem> items;
        for (const Scored &s : std::as_const(scored)) {
            if (items.size() >= kMaxResults)
                break;
            items.append(s.item);
        }

        return ResponseBuilder::success(MessageType::Search, Action::Success, items);
    }

    case Action::GetUserAvatar: {
        int userId;
        in >> userId;
        qDebug() << "GetUserAvatar" << userId;

        QByteArray bytes = _userService->getAvatar(userId);
        if (bytes.isEmpty())
            return ResponseBuilder::error(MessageType::Search, "Search GetUserAvatar: empty");

        return ResponseBuilder::success(MessageType::Search,
                                        Action::UserAvatarData,
                                        userId,
                                        _userService->getAvatarVersion(userId),
                                        bytes);
    }
    case Action::GetChatAvatar: {
        int chatId;
        in >> chatId;
        qDebug() << "GetChatAvatar" << chatId;

        QByteArray bytes = _chatService->getChatAvatar(chatId, userId);
        if (bytes.isEmpty())
            return ResponseBuilder::error(MessageType::Search, "GetChatAvatar: empty");

        HandlerResult result = ResponseBuilder::success(MessageType::Chat,
                                                        Action::ChatAvatarData,
                                                        chatId,
                                                        _chatService->getAvatarVersion(chatId),
                                                        bytes);
        return result;
    }

    default:
        return ResponseBuilder::error(MessageType::Message, "Unknown action");
    }
}
