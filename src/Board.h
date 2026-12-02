#pragma once

#include <memory>
#include "Piece.h"

class Board {
private:
    std::unique_ptr<Piece> grid[8][8];
    bool kingCaptured = false;

    void placeBackRank(int row, Color color);

public:
    Board();

    const Piece* at(int row, int col) const { return grid[row][col].get(); }
    bool isKingCaptured() const { return kingCaptured; }

    static bool inside(int r, int c) { return r >= 0 && r < 8 && c >= 0 && c < 8; }

    bool pathClear(int fr, int fc, int tr, int tc) const;

    bool canMove(int fr, int fc, int tr, int tc) const;

    void move(int fr, int fc, int tr, int tc, Color turn);
};
