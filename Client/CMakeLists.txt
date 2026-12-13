cmake_minimum_required(VERSION 3.16)
project(Client VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network Sql Widgets)
qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appClient
    cpp/main.cpp
)

set_source_files_properties(
    qml/utils/Geometry.qml
    qml/utils/Styles.qml
    PROPERTIES QT_QML_SINGLETON_TYPE TRUE
)

qt_add_resources(appClient "images"
    PREFIX "/images"
    FILES assets/logo.svg
)

if(ANDROID)
    set(MESSENGER_CERT ${CMAKE_CURRENT_SOURCE_DIR}/../certs/server.crt)
    if(EXISTS ${MESSENGER_CERT})
        qt_add_resources(appClient "certs"
            PREFIX "/certs"
            BASE ${CMAKE_CURRENT_SOURCE_DIR}/../certs
            FILES ${MESSENGER_CERT}
        )
    else()
        message(WARNING "certs/server.crt не знайдено: клієнт для Android не зможе перевірити сертифікат сервера")
    endif()

    include(FetchContent)
    if(DEFINED ENV{ANDROID_OPENSSL_DIR} AND EXISTS "$ENV{ANDROID_OPENSSL_DIR}/android_openssl.cmake")
        include("$ENV{ANDROID_OPENSSL_DIR}/android_openssl.cmake")
    else()
        FetchContent_Declare(android_openssl
            DOWNLOAD_EXTRACT_TIMESTAMP true
            URL https://github.com/KDAB/android_openssl/archive/refs/heads/master.zip
        )
        FetchContent_MakeAvailable(android_openssl)
        include(${android_openssl_SOURCE_DIR}/android_openssl.cmake)
    endif()
    add_android_openssl_libraries(appClient)
endif()

qt_add_qml_module(appClient
    URI Client
    VERSION 1.0
    QML_FILES
        qml/Main.qml

        qml/library/PageTemplate.qml
        qml/library/Icon.qml
        qml/library/InputField.qml
        qml/library/ActionButton.qml
        qml/library/ThemedDialog.qml
        qml/library/ThemedItemDelegate.qml
        qml/library/UserInfoDialog.qml
        qml/library/PrimaryButton.qml
        qml/library/PageHeader.qml
        qml/library/HighlightedText.qml
        qml/library/EmojiPanel.qml
        qml/library/Avatar.qml
        qml/library/SegmentedControl.qml

        qml/pages/HomePage/HomePage.qml
        qml/pages/HomePage/SettingsPage.qml
        qml/pages/HomePage/ContactsPage.qml

        qml/pages/ChatsPage/ChatsPage.qml
        qml/pages/ChatsPage/ChatPage/ChatPage.qml
        qml/pages/ChatsPage/SearchPage.qml

        qml/pages/ProfilePage/ProfilePage.qml
        qml/pages/ProfilePage/EditProfilePage.qml

        qml/pages/AuthPages/LoginPage/LoginPage.qml
        qml/pages/AuthPages/LoginPage/LoadingPage.qml
        qml/pages/AuthPages/RegisterPage/RegisterPage.qml
        qml/pages/AuthPages/ForgotPasswordPage/ForgotPasswordPage.qml

        qml/common/Footer.qml
        qml/common/Header.qml

        qml/utils/Styles.qml
        qml/utils/Geometry.qml
        qml/utils/components/ChatColors.qml
        qml/utils/components/InputFieldColors.qml

    SOURCES
        cpp/network/Client.cpp
        cpp/network/Connection.cpp

        cpp/models/ChatModel.cpp
        cpp/models/ContextModel.cpp
        cpp/models/SessionModel.cpp
        cpp/models/SearchModel.cpp
        cpp/models/MessageModel.cpp
        cpp/models/MessageSearchModel.cpp
        cpp/models/UserModel.cpp

        cpp/services/MessageService.cpp
        cpp/services/AuthService.cpp
        cpp/services/SearchService.cpp
        cpp/services/ChatService.cpp
        cpp/services/SessionService.cpp
        cpp/services/AvatarEncoder.cpp
        cpp/services/NotificationService.cpp
        cpp/services/UserService.cpp

        cpp/viewmodels/AppViewModel.cpp
        cpp/viewmodels/AuthViewModel.cpp
        cpp/viewmodels/ChatViewModel.cpp
        cpp/viewmodels/SearchViewModel.cpp
        cpp/viewmodels/ErrorViewModel.hpp
        cpp/viewmodels/MessageViewModel.cpp
        cpp/viewmodels/SessionViewModel.cpp
        cpp/viewmodels/SettingsViewModel.cpp

        cpp/handlers/HandlerRegistry.cpp
        cpp/handlers/AuthHandler.cpp
        cpp/handlers/SearchHandler.cpp
        cpp/handlers/ChatHandler.cpp
        cpp/handlers/IHandler.hpp
        cpp/handlers/MessageHandler.cpp
        cpp/handlers/UserHandler.cpp

        cpp/database/DatabaseManager.cpp
        cpp/database/ChatTable.cpp
        cpp/database/MessageTable.cpp
        cpp/database/UserTable.cpp
)

set_target_properties(appClient PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appClient
    PRIVATE
        Qt6::Quick
        Qt6::Network
        Qt6::Sql
        Qt6::Widgets
        Common
)

include(GNUInstallDirs)
install(TARGETS appClient
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
