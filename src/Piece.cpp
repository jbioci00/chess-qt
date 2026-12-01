#include "Piece.h"
#include "Board.h"
#include <cstdlib>

bool Rook::isValidMove(int fr, int fc, int tr, int tc, const Board& b) const {
    if (fr != tr && fc != tc) return false;          // samo ravno
    return b.pathClear(fr, fc, tr, tc);
}

bool Bishop::isValidMove(int fr, int fc, int tr, int tc, const Board& b) const {
    if (std::abs(tr - fr) != std::abs(tc - fc)) return false;   // samo dijagonalno
    return b.pathClear(fr, fc, tr, tc);
}

bool Queen::isValidMove(int fr, int fc, int tr, int tc, const Board& b) const {
    bool straight = (fr == tr || fc == tc);
    bool diagonal = (std::abs(tr - fr) == std::abs(tc - fc));
    if (!straight && !diagonal) return false;
    return b.pathClear(fr, fc, tr, tc);
}

bool Knight::isValidMove(int fr, int fc, int tr, int tc, const Board&) const {
    int dr = std::abs(tr - fr), dc = std::abs(tc - fc);
    return (dr == 1 && dc == 2) || (dr == 2 && dc == 1);       // skace, ne treba put
}

bool King::isValidMove(int fr, int fc, int tr, int tc, const Board&) const {
    return std::abs(tr - fr) <= 1 && std::abs(tc - fc) <= 1;
}

bool Pawn::isValidMove(int fr, int fc, int tr, int tc, const Board& b) const {
    int dir = (color == Color::White) ? -1 : 1;      // bijeli idu prema redu 0
    int startRow = (color == Color::White) ? 6 : 1;
    const Piece* target = b.at(tr, tc);

    if (fc == tc && !target) {                        // naprijed na prazno polje
        if (tr - fr == dir) return true;
        if (fr == startRow && tr - fr == 2 * dir && !b.at(fr + dir, fc))
            return true;                              // dva polja s pocetka
    }
    if (std::abs(tc - fc) == 1 && tr - fr == dir && target)   // hvatanje dijagonalno
        return true;
    return false;
}
