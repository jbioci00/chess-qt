#include "ChessWidget.h"

#include <QFontMetrics>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <algorithm>
#include <stdexcept>

namespace {
const QColor kBackground(38, 36, 33);
const QColor kLight(240, 217, 181);
const QColor kDark(181, 136, 99);
const QColor kSelected(246, 246, 105, 180);
const QColor kHint(0, 0, 0, 60);

QString glyph(char symbol) {
    switch (symbol) {
        case 'K': return QString(QChar(0x265A));
        case 'Q': return QString(QChar(0x265B));
        case 'R': return QString(QChar(0x265C));
        case 'B': return QString(QChar(0x265D));
        case 'N': return QString(QChar(0x265E));
        case 'P': return QString(QChar(0x265F));
    }
    return QString();
}
}

ChessWidget::ChessWidget(QWidget* parent) : QWidget(parent) {}

QSize ChessWidget::sizeHint() const { return QSize(640, 640); }
QSize ChessWidget::minimumSizeHint() const { return QSize(320, 320); }

int ChessWidget::squareSize() const {
    return std::min(width(), height()) / 8;
}

QString ChessWidget::turnText() const {
    return turn == Color::White ? "Bijeli na potezu" : "Crni na potezu";
}

QPoint ChessWidget::boardOrigin() const {
    int s = squareSize();
    return QPoint((width() - 8 * s) / 2, (height() - 8 * s) / 2);
}

bool ChessWidget::squareAt(const QPoint& pos, int& row, int& col) const {
    int s = squareSize();
    if (s <= 0) return false;
    QPoint o = boardOrigin();
    int x = pos.x() - o.x();
    int y = pos.y() - o.y();
    if (x < 0 || y < 0) return false;
    col = x / s;
    row = y / s;
    return Board::inside(row, col);
}

void ChessWidget::drawPiece(QPainter& painter, const QRect& cell,
                            const Piece& piece) const {
    QFont font("Segoe UI Symbol");
    font.setPixelSize(int(cell.height() * 0.78));

    const QString text = glyph(piece.symbol());
    QFontMetricsF metrics(font);
    QRectF bounds = metrics.tightBoundingRect(text);

    QPointF baseline(cell.center().x() - bounds.center().x(),
                     cell.center().y() - bounds.center().y());

    QPainterPath path;
    path.addText(baseline, font, text);

    bool white = piece.getColor() == Color::White;
    qreal outline = std::max(1.0, cell.height() / 40.0);
    painter.setPen(QPen(white ? QColor(40, 40, 40) : QColor(230, 230, 230, 150), outline));
    painter.setBrush(white ? QColor(250, 250, 250) : QColor(30, 30, 30));
    painter.drawPath(path);
}

void ChessWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), kBackground);

    const int s = squareSize();
    const QPoint o = boardOrigin();

    QFont coordFont = font();
    coordFont.setPixelSize(std::max(10, s / 6));
    coordFont.setBold(true);

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            QRect cell(o.x() + c * s, o.y() + r * s, s, s);
            bool light = (r + c) % 2 == 0;
            painter.fillRect(cell, light ? kLight : kDark);

            if (r == selRow && c == selCol) {
                painter.fillRect(cell, kSelected);
            } else if (selRow >= 0 && board.canMove(selRow, selCol, r, c)) {
                if (board.at(r, c)) {
                    painter.setBrush(Qt::NoBrush);
                    painter.setPen(QPen(kHint, s / 12.0));
                    qreal m = s * 0.06;
                    painter.drawEllipse(QRectF(cell).adjusted(m, m, -m, -m));
                } else {
                    painter.setPen(Qt::NoPen);
                    painter.setBrush(kHint);
                    painter.drawEllipse(QPointF(cell.center()), s / 7.0, s / 7.0);
                }
            }

            painter.setFont(coordFont);
            painter.setPen(light ? kDark : kLight);
            if (c == 0)
                painter.drawText(cell.adjusted(4, 2, 0, 0), Qt::AlignLeft | Qt::AlignTop,
                                 QString::number(8 - r));
            if (r == 7)
                painter.drawText(cell.adjusted(0, 0, -4, -2), Qt::AlignRight | Qt::AlignBottom,
                                 QString(QChar(char16_t(u'a' + c))));

            if (const Piece* piece = board.at(r, c))
                drawPiece(painter, cell, *piece);
        }
    }
}

void ChessWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::LeftButton || board.isKingCaptured())
        return;

    int row, col;
    if (!squareAt(event->position().toPoint(), row, col))
        return;

    const Piece* p = board.at(row, col);

    if (selRow < 0) {
        if (p && p->getColor() == turn) {
            selRow = row;
            selCol = col;
        } else {
            emit statusChanged("Odaberi svoju figuru.");
        }
    } else if (row == selRow && col == selCol) {
        selRow = selCol = -1;
    } else if (p && p->getColor() == turn) {
        selRow = row;
        selCol = col;
    } else {
        try {
            board.move(selRow, selCol, row, col, turn);
            selRow = selCol = -1;
            if (!board.isKingCaptured()) {
                turn = (turn == Color::White) ? Color::Black : Color::White;
                emit statusChanged(turnText());
            } else {
                emit statusChanged(turn == Color::White ? "Bijeli pobjeduje!"
                                                        : "Crni pobjeduje!");
            }
        } catch (const std::invalid_argument& e) {
            emit statusChanged(QString("Greska: ") + e.what());
        }
    }

    update();
}
