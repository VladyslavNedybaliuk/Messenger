#include "AvatarStorage.hpp"
#include "database/ChatTable.hpp"
#include "database/DatabaseManager.hpp"
#include "database/UserTable.hpp"
#include "handlers/HandlerRegistry.hpp"
#include "models/SearchModel.hpp"
#include "models/SessionModel.hpp"
#include "network/Client.hpp"
#include "services/AuthService.hpp"
#include "services/ChatService.hpp"
#include "services/MessageService.hpp"
#include "services/NotificationService.hpp"
#include "services/SearchService.hpp"
#include "services/UserService.hpp"
#include "viewmodels/AppViewModel.hpp"
#include <QGuiApplication>
#include "viewmodels/AuthViewModel.hpp"
#include "viewmodels/ChatViewModel.hpp"
#include "viewmodels/MessageViewModel.hpp"
#include "viewmodels/SearchViewModel.hpp"
#include "viewmodels/SessionViewModel.hpp"
#include "viewmodels/SettingsViewModel.hpp"

#include <QApplication>
#include <QDir>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QStandardPaths>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates));
    app.setOrganizationName("HoneyMessenger");
    app.setApplicationName("MessengerClient");

    QQmlApplicationEngine engine;

    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    auto db = new DatabaseManager(dataDir + "/messengerClient.db");
    auto chatTable = new ChatTable(db);
    auto messageTable = new MessageTable(db);
    auto userTable = new UserTable(db);

    auto avatarStorage = new AvatarStorage(
        QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + "/avatars");

    auto sessionModel = new SessionModel(avatarStorage, &app);
    auto userModel = new UserModel(userTable, avatarStorage);
    auto searchModel = new SearchModel(userTable, userModel, avatarStorage);
    auto chatModel = new ChatModel(chatTable, userTable, userModel, messageTable, avatarStorage);
    auto messageModel = new MessageModel(messageTable, sessionModel, chatModel);
    auto messageSearchModel = new MessageSearchModel(chatModel, sessionModel);

    auto errorViewModel = new ErrorViewModel;

    HandlerRegistry handlerRegistry(errorViewModel,
                                    sessionModel,
                                    chatModel,
                                    userModel,
                                    messageModel,
                                    messageSearchModel,
                                    searchModel,
                                    avatarStorage);

    auto client = new Client(handlerRegistry, &app);

    auto authService = new AuthService(client, sessionModel, &app);
    auto searchService = new SearchService(client, searchModel, avatarStorage, &app);
    auto chatService = new ChatService(client, chatModel, sessionModel, avatarStorage, &app);
    auto messageService = new MessageService(client, chatModel, messageModel, &app);
    auto sessionService = new SessionService(client, sessionModel, &app);
    QObject::connect(sessionService,
                     &SessionService::errorOccurred,
                     errorViewModel,
                     &ErrorViewModel::report);
    auto userService = new UserService(client, userModel, chatModel, searchModel, &app);

    auto settingsViewModel = new SettingsViewModel(&engine);
    QObject::connect(chatService,
                     &ChatService::errorOccurred,
                     errorViewModel,
                     &ErrorViewModel::report);

#ifdef Q_OS_ANDROID
    const QString defaultHost = QStringLiteral("10.0.2.2");
#else
    const QString defaultHost = QStringLiteral("26.37.177.75");
#endif
    const QString host = qEnvironmentVariable("MESSENGER_HOST", defaultHost);
    const quint16 port = qEnvironmentVariable("MESSENGER_PORT").isEmpty()
                             ? quint16(1234)
                             : qEnvironmentVariable("MESSENGER_PORT").toUShort();
    client->connectToServer(host, port);

    auto authViewModel = new AuthViewModel(authService, &engine);
    auto appViewModel = new AppViewModel(sessionModel, authService, authViewModel, &engine);
    auto searchViewModel = new SearchViewModel(searchService,
                                               searchModel,
                                               chatModel,
                                               messageModel,
                                               messageService,
                                               &engine);
    auto chatViewModel = new ChatViewModel(chatModel,
                                           messageModel,
                                           chatService,
                                           messageService,
                                           &engine);
    auto messageViewModel = new MessageViewModel(messageModel, messageService, messageSearchModel, &engine);
    auto sessionViewModel = new SessionViewModel(sessionModel, sessionService);

    QObject::connect(messageModel,
                     &MessageModel::incomingMessage,
                     chatModel,
                     [chatModel](int chatId, int senderId, const QString &) {
                         chatModel->clearTyping(chatId, senderId);
                     });
    messageModel->setViewingCheck([appViewModel] {
        return QGuiApplication::applicationState() == Qt::ApplicationActive
               && appViewModel->currentPage() == ContextModel::CHAT_PAGE;
    });
    QObject::connect(appViewModel, &AppViewModel::currentPageChanged, messageModel, &MessageModel::onViewingChanged);
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, messageModel, &MessageModel::onViewingChanged);
    auto notificationService = new NotificationService(chatModel,
                                                       settingsViewModel,
                                                       appViewModel,
                                                       &app);
    QObject::connect(messageModel,
                     &MessageModel::incomingMessage,
                     notificationService,
                     &NotificationService::onIncomingMessage);
    QObject::connect(notificationService, &NotificationService::chatActivated, &app, [&](int chatId) {
        chatViewModel->openChatById(chatId);
        appViewModel->setCurrentPage(ContextModel::CHAT_PAGE);
        if (auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().value(0))) {
            window->show();
            window->raise();
            window->requestActivate();
        }
    });

    QObject::connect(sessionModel, &SessionModel::loggedOut, &app, [=]() {
        db->clearAll();
        chatModel->clear();
        messageModel->clear();
        messageSearchModel->clear();
        searchModel->clear();
    });

    qmlRegisterUncreatableType<ContextModel>("Client.ContextModel",
                                             1,
                                             0,
                                             "ContextModel",
                                             "Enum only");
    engine.rootContext()->setContextProperty("appVM", appViewModel);
    engine.rootContext()->setContextProperty("authVM", authViewModel);
    engine.rootContext()->setContextProperty("searchVM", searchViewModel);
    engine.rootContext()->setContextProperty("chatVM", chatViewModel);
    engine.rootContext()->setContextProperty("messageVM", messageViewModel);
    engine.rootContext()->setContextProperty("errorVM", errorViewModel);
    engine.rootContext()->setContextProperty("sessionVM", sessionViewModel);
    engine.rootContext()->setContextProperty("settingsVM", settingsViewModel);

    engine.loadFromModule("Client", "Main");

    return app.exec();
}
