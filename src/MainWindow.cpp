#include "MainWindow.h"

#include <QApplication>
#include <QLabel>
#include <QMenuBar>
#include <QStatusBar>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Sah");
    resize(640, 720);

    // Izbornik "Igra"
    QMenu* gameMenu = menuBar()->addMenu("&Igra");

    QAction* newAction = gameMenu->addAction("&Nova igra");
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainWindow::newGame);

    gameMenu->addSeparator();

    QAction* quitAction = gameMenu->addAction("&Izlaz");
    connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);

    // Privremeno: tekst umjesto ploce (ploca dolazi u sljedecem koraku)
    auto* placeholder = new QLabel("Ovdje ce biti ploca", this);
    placeholder->setAlignment(Qt::AlignCenter);
    setCentralWidget(placeholder);

    statusBar()->showMessage("Spremno");
}

void MainWindow::newGame() {
    statusBar()->showMessage("Nova igra", 2000);
}
