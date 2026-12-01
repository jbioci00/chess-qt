#pragma once

#include <memory>
#include "Piece.h"

// Ploca 8x8; red 0 je gore (crni), red 7 dolje (bijeli)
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

    // jesu li sva polja izmedu (fr,fc) i (tr,tc) prazna
    bool pathClear(int fr, int fc, int tr, int tc) const;

    // smije li figura s (fr,fc) na (tr,tc), bez bacanja iznimke
    bool canMove(int fr, int fc, int tr, int tc) const;

    // izvodi potez; baca std::invalid_argument ako nije dopusten
    void move(int fr, int fc, int tr, int tc, Color turn);
};
