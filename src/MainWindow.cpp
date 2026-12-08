#include "MainWindow.h"
#include "ChessWidget.h"

#include <QApplication>
#include <QMenuBar>
#include <QStatusBar>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Sah");
    resize(680, 760);

    chess = new ChessWidget(this);
    setCentralWidget(chess);

    QMenu* gameMenu = menuBar()->addMenu("&Igra");

    QAction* newAction = gameMenu->addAction("&Nova igra");
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainWindow::newGame);

    gameMenu->addSeparator();

    QAction* quitAction = gameMenu->addAction("&Izlaz");
    connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);

    connect(chess, &ChessWidget::statusChanged, this,
            [this](const QString& text) { statusBar()->showMessage(text); });

    statusBar()->showMessage(chess->turnText());
}

void MainWindow::newGame() {
    statusBar()->showMessage("Nova igra", 2000);
}
