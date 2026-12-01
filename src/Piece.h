#pragma once

enum class Color { White, Black };

class Board;

// Apstraktna figura: svaka konkretna figura zna svoj znak i pravilo kretanja
class Piece {
protected:
    Color color;

public:
    explicit Piece(Color c) : color(c) {}
    virtual ~Piece() = default;

    Color getColor() const { return color; }
    virtual char symbol() const = 0;   // veliko slovo: P, R, N, B, Q, K
    virtual bool isValidMove(int fr, int fc, int tr, int tc,
                             const Board& board) const = 0;
};

class Rook : public Piece {
public:
    using Piece::Piece;
    char symbol() const override { return 'R'; }
    bool isValidMove(int fr, int fc, int tr, int tc, const Board& b) const override;
};

class Bishop : public Piece {
public:
    using Piece::Piece;
    char symbol() const override { return 'B'; }
    bool isValidMove(int fr, int fc, int tr, int tc, const Board& b) const override;
};

class Queen : public Piece {
public:
    using Piece::Piece;
    char symbol() const override { return 'Q'; }
    bool isValidMove(int fr, int fc, int tr, int tc, const Board& b) const override;
};

class Knight : public Piece {
public:
    using Piece::Piece;
    char symbol() const override { return 'N'; }
    bool isValidMove(int fr, int fc, int tr, int tc, const Board& b) const override;
};

class King : public Piece {
public:
    using Piece::Piece;
    char symbol() const override { return 'K'; }
    bool isValidMove(int fr, int fc, int tr, int tc, const Board& b) const override;
};

class Pawn : public Piece {
public:
    using Piece::Piece;
    char symbol() const override { return 'P'; }
    bool isValidMove(int fr, int fc, int tr, int tc, const Board& b) const override;
};
