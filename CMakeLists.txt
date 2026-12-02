cmake_minimum_required(VERSION 3.16)
project(chess-qt VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(chess-qt WIN32
    src/main.cpp
    src/MainWindow.h src/MainWindow.cpp
    src/ChessWidget.h src/ChessWidget.cpp
    src/Piece.h src/Piece.cpp
    src/Board.h src/Board.cpp
)

target_link_libraries(chess-qt PRIVATE Qt6::Widgets)
