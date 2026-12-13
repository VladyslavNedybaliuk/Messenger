cmake_minimum_required(VERSION 3.16)
project(Messenger VERSION 0.1 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(Common STATIC
    common/src/AvatarStorage.cpp
    common/models/Profile.hpp
    common/models/PresenceEntry.hpp
)
target_include_directories(Common PUBLIC
    ${CMAKE_SOURCE_DIR}/common/inc
    ${CMAKE_SOURCE_DIR}/common/models
)
target_link_libraries(Common PUBLIC Qt6::Core)

if(NOT ANDROID)
    add_subdirectory(Server)
endif()
add_subdirectory(Client)

option(MESSENGER_BUILD_TESTS "Build GoogleTest tests and the benchmark" OFF)
if(MESSENGER_BUILD_TESTS AND NOT ANDROID)
    enable_testing()
    add_subdirectory(tests)
endif()

include(GNUInstallDirs)

set(CPACK_GENERATOR "ZIP")
set(CPACK_PACKAGE_NAME "Messenger")
set(CPACK_PACKAGE_VENDOR "Messenger")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "Messenger")
include(CPack)
