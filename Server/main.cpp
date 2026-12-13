#include "AvatarStorage.hpp"
#include "database/ChatMemberTable.hpp"
#include "database/ChatTable.hpp"
#include "database/DatabaseManager.hpp"
#include "database/MessageTable.hpp"
#include "database/UserTable.hpp"
#include "handlers/HandlerRegistry.hpp"
#include "network/Server.hpp"
#include "services/AuthService.hpp"
#include "services/MessageService.hpp"
#include "services/UserService.hpp"

#include <QCoreApplication>
#include <QStandardPaths>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    DatabaseManager db("messengerServer.db");

    UserTable userTable(&db);
    ChatTable chatTable(&db);
    ChatMemberTable chatMemberTable(&db);
    MessageTable messageTable(&db);

    AvatarStorage avatarStorage(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                                + "/avatars");

    AuthService authService(&userTable);
    UserService userService(&userTable, &avatarStorage);
    ChatService chatService(&chatTable, &chatMemberTable, &userService, &avatarStorage);
    MessageService messageService(&messageTable, &chatTable, &chatMemberTable, &chatService);

    HandlerRegistry handlerRegistry(&authService, &userService, &chatService, &messageService);

    Server server(handlerRegistry, &userService, &chatService);
    if (!server.startServer(1234))
        return 1;

    return app.exec();
}
