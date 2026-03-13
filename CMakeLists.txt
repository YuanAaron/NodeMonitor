cmake_minimum_required(VERSION 3.16)
project(NodeMonitor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

set(SOURCES
    main.cpp
    MainWindow.cpp
    FileUploadWindow.cpp
    SettingsWindow.cpp
    TaskWindow.cpp
)

set(HEADERS
    MainWindow.h
    FileUploadWindow.h
    SettingsWindow.h
    TaskWindow.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
)
