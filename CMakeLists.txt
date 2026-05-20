cmake_minimum_required(VERSION 3.24)
project(ChetReplay VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_POSITION_INDEPENDENT_CODE OFF)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

include(FetchContent)
FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog.git
  GIT_TAG v1.12.0
)
FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.2
)
FetchContent_MakeAvailable(spdlog)
FetchContent_Populate(nlohmann_json)
add_library(nlohmann_json_header_only INTERFACE)
target_include_directories(nlohmann_json_header_only INTERFACE ${nlohmann_json_SOURCE_DIR}/include)
add_library(nlohmann_json::nlohmann_json ALIAS nlohmann_json_header_only)

add_executable(ChetReplay
    src/main.cpp
    src/app/Application.cpp
    src/app/AppController.cpp
    src/ui/MainWindow.cpp
    src/ui/PageWidget.cpp
    src/settings/SettingsManager.cpp
    src/logging/Logger.cpp
    src/hotkeys/HotkeyManager.cpp
    src/replay/ReplayBuffer.cpp
    src/screenshot/ScreenshotManager.cpp
    src/update/UpdateManager.cpp
    src/recovery/RecoveryManager.cpp
    src/storage/StorageUtils.cpp
    src/recording/RecordingManager.cpp
    src/profiles/ProfileManager.cpp
    src/diagnostics/DiagnosticsManager.cpp
    src/game_detection/GameDetectionManager.cpp
)

target_include_directories(ChetReplay PRIVATE src)

target_link_libraries(ChetReplay PRIVATE
    Qt6::Widgets
    spdlog::spdlog_header_only
    nlohmann_json::nlohmann_json
)

if(MSVC)
    target_compile_options(ChetReplay PRIVATE /W4 /permissive-)
endif()
