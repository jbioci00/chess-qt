#pragma once

#include <QMainWindow>

class ChessWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    ChessWidget* chess;

    void newGame();
};
