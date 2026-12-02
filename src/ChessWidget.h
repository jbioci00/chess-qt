#pragma once

#include <QWidget>
#include "Board.h"

class QPainter;

class ChessWidget : public QWidget {
    Q_OBJECT

public:
    explicit ChessWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

private:
    Board board;

    int squareSize() const;
    QPoint boardOrigin() const;
    void drawPiece(QPainter& painter, const QRect& cell, const Piece& piece) const;
};
