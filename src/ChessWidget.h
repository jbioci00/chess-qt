#pragma once

#include <QWidget>
#include "Board.h"

class QPainter;

class ChessWidget : public QWidget {
    Q_OBJECT

public:
    explicit ChessWidget(QWidget* parent = nullptr);

    QString turnText() const;

signals:
    void statusChanged(const QString& text);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

private:
    Board board;
    Color turn = Color::White;
    int selRow = -1;
    int selCol = -1;

    int squareSize() const;
    QPoint boardOrigin() const;
    bool squareAt(const QPoint& pos, int& row, int& col) const;
    void drawPiece(QPainter& painter, const QRect& cell, const Piece& piece) const;
};
