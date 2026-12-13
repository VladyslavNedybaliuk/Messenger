cmake_minimum_required(VERSION 3.16)
project(Server VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Network Sql)
qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appServer
    main.cpp

    network/Server.cpp
    network/ClientSession.cpp
    network/ClientConnection.cpp

    handlers/IHandler.hpp
    handlers/HandlerRegistry.cpp
    handlers/AuthHandler.cpp
    handlers/RegisterHandler.cpp
    handlers/ChatHandler.cpp
    handlers/MessageHandler.cpp
    handlers/UserHandler.cpp
    handlers/SearchHandler.cpp

    services/AuthService.cpp
    services/ChatService.cpp
    services/MessageService.cpp
    services/UserService.cpp

    database/ITable.hpp
    database/DatabaseManager.cpp
    database/UserTable.cpp
    database/ChatTable.cpp
    database/ChatMemberTable.cpp
    database/MessageTable.cpp
    handlers/HandlerResult.hpp
    handlers/ResponseBuilder.hpp
    models/SearchRanker.hpp
)

set_target_properties(appServer PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
)

target_link_libraries(appServer
    PRIVATE
        Qt6::Core
        Qt6::Network
        Qt6::Sql
        Common
)

include(GNUInstallDirs)
install(TARGETS appServer
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
