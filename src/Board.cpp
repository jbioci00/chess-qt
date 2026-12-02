#include "Board.h"
#include <stdexcept>
#include <utility>

Board::Board() {
    for (int c = 0; c < 8; c++) {
        grid[1][c] = std::make_unique<Pawn>(Color::Black);
        grid[6][c] = std::make_unique<Pawn>(Color::White);
    }
    placeBackRank(0, Color::Black);
    placeBackRank(7, Color::White);
}

void Board::placeBackRank(int row, Color color) {
    grid[row][0] = std::make_unique<Rook>(color);
    grid[row][1] = std::make_unique<Knight>(color);
    grid[row][2] = std::make_unique<Bishop>(color);
    grid[row][3] = std::make_unique<Queen>(color);
    grid[row][4] = std::make_unique<King>(color);
    grid[row][5] = std::make_unique<Bishop>(color);
    grid[row][6] = std::make_unique<Knight>(color);
    grid[row][7] = std::make_unique<Rook>(color);
}

bool Board::pathClear(int fr, int fc, int tr, int tc) const {
    // smjer je -1, 0 ili 1
    int sr = (tr > fr) - (tr < fr);
    int sc = (tc > fc) - (tc < fc);
    int r = fr + sr, c = fc + sc;
    while (r != tr || c != tc) {
        if (grid[r][c]) return false;
        r += sr;
        c += sc;
    }
    return true;
}

// isto ko move ali bez iznimke, treba mi za oznacavanje poteza
bool Board::canMove(int fr, int fc, int tr, int tc) const {
    if (!inside(fr, fc) || !inside(tr, tc)) return false;
    if (fr == tr && fc == tc) return false;
    const Piece* p = grid[fr][fc].get();
    if (!p) return false;
    const Piece* target = grid[tr][tc].get();
    if (target && target->getColor() == p->getColor()) return false;
    return p->isValidMove(fr, fc, tr, tc, *this);
}

void Board::move(int fr, int fc, int tr, int tc, Color turn) {
    if (!inside(fr, fc) || !inside(tr, tc))
        throw std::invalid_argument("Polje je izvan ploce");
    if (fr == tr && fc == tc)
        throw std::invalid_argument("Moras pomaknuti figuru");

    Piece* p = grid[fr][fc].get();
    if (!p)
        throw std::invalid_argument("Na tom polju nema figure");
    if (p->getColor() != turn)
        throw std::invalid_argument("To nije tvoja figura");

    const Piece* target = grid[tr][tc].get();
    if (target && target->getColor() == turn)
        throw std::invalid_argument("Ne mozes uzeti vlastitu figuru");
    if (!p->isValidMove(fr, fc, tr, tc, *this))
        throw std::invalid_argument("Taj potez nije dopusten za tu figuru");

    // nema saha ni mata, igra je gotova kad se pojede kralj
    if (target && target->symbol() == 'K')
        kingCaptured = true;
    grid[tr][tc] = std::move(grid[fr][fc]);
}
