cmake_minimum_required(VERSION 3.21)

project(ChessProject VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(ChessProject
    app/main.cpp

    src/Board.cpp

	src/BotPlayer.cpp

    src/gui/ChessBoardWidget.cpp
    include/gui/ChessBoardWidget.h
)

target_include_directories(ChessProject PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(ChessProject PRIVATE
    Qt6::Widgets
)