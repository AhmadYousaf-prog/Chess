#pragma once

#include <cmath>

enum Color { WHITE, BLACK, NONE };

class Piece
{
protected:
    Color color;
    char  symbol;

public:
    Piece(Color c, char s) : color(c), symbol(s) {}
    virtual ~Piece() {}

    Color getColor()  const { return color; }
    char  getSymbol() const { return symbol; }

    virtual bool isValidMove(int fr, int fc, int tr, int tc,
        Piece* board[8][8]) const = 0;
    virtual char getType() const = 0;

protected:
    bool isEnemy(Piece* other) const
    {
        return other && other->getColor() != color;
    }
    bool isFriendly(Piece* other) const
    {
        return other && other->getColor() == color;
    }
    static bool straightPathClear(int fr, int fc, int tr, int tc,
        Piece* board[8][8])
    {
        if (fr == tr) {
            int step = (tc > fc) ? 1 : -1;
            for (int c = fc + step; c != tc; c += step)
                if (board[fr][c]) return false;
        }
        else {
            int step = (tr > fr) ? 1 : -1;
            for (int r = fr + step; r != tr; r += step)
                if (board[r][fc]) return false;
        }
        return true;
    }
    static bool diagPathClear(int fr, int fc, int tr, int tc,
        Piece* board[8][8])
    {
        int rStep = (tr > fr) ? 1 : -1;
        int cStep = (tc > fc) ? 1 : -1;
        int r = fr + rStep, c = fc + cStep;
        while (r != tr && c != tc)
        {
            if (board[r][c]) return false;
            r += rStep;
            c += cStep;
        }
        return true;
    }
};

class Pawn : public Piece
{
public:
    explicit Pawn(Color c) : Piece(c, c == WHITE ? 'P' : 'p') {}
    char getType() const override { return 'P'; }

    bool isValidMove(int fr, int fc, int tr, int tc,
        Piece* board[8][8]) const override
    {
        int dir = (color == WHITE) ? -1 : 1;
        int startRow = (color == WHITE) ? 6 : 1;

        if (fc == tc && tr == fr + dir && !board[tr][tc])
            return true;

        if (fc == tc && fr == startRow &&
            tr == fr + 2 * dir &&
            !board[fr + dir][fc] && !board[tr][tc])
            return true;

        if (tr == fr + dir && abs(tc - fc) == 1 && isEnemy(board[tr][tc]))
            return true;

        return false;
    }
};

class Rook : public Piece
{
public:
    explicit Rook(Color c) : Piece(c, c == WHITE ? 'R' : 'r') {}
    char getType() const override { return 'R'; }

    bool isValidMove(int fr, int fc, int tr, int tc,
        Piece* board[8][8]) const override
    {
        if (fr != tr && fc != tc)      return false;
        if (isFriendly(board[tr][tc])) return false;
        return straightPathClear(fr, fc, tr, tc, board);
    }
};

class Knight : public Piece
{
public:
    explicit Knight(Color c) : Piece(c, c == WHITE ? 'N' : 'n') {}
    char getType() const override { return 'N'; }

    bool isValidMove(int fr, int fc, int tr, int tc,
        Piece* board[8][8]) const override
    {
        if (isFriendly(board[tr][tc])) return false;
        int dr = abs(tr - fr), dc = abs(tc - fc);
        return (dr == 2 && dc == 1) || (dr == 1 && dc == 2);
    }
};

class Bishop : public Piece
{
public:
    explicit Bishop(Color c) : Piece(c, c == WHITE ? 'B' : 'b') {}
    char getType() const override { return 'B'; }

    bool isValidMove(int fr, int fc, int tr, int tc,
        Piece* board[8][8]) const override
    {
        if (abs(tr - fr) != abs(tc - fc)) return false;
        if (isFriendly(board[tr][tc]))    return false;
        return diagPathClear(fr, fc, tr, tc, board);
    }
};

class Queen : public Piece
{
public:
    explicit Queen(Color c) : Piece(c, c == WHITE ? 'Q' : 'q') {}
    char getType() const override { return 'Q'; }

    bool isValidMove(int fr, int fc, int tr, int tc,
        Piece* board[8][8]) const override
    {
        if (isFriendly(board[tr][tc])) return false;

        bool straight = (fr == tr || fc == tc);
        bool diagonal = (abs(tr - fr) == abs(tc - fc));

        if (!straight && !diagonal) return false;

        return straight ? straightPathClear(fr, fc, tr, tc, board)
            : diagPathClear(fr, fc, tr, tc, board);
    }
};

class King : public Piece
{
public:
    explicit King(Color c) : Piece(c, c == WHITE ? 'K' : 'k') {}
    char getType() const override { return 'K'; }

    bool isValidMove(int fr, int fc, int tr, int tc,
        Piece* board[8][8]) const override
    {
        if (isFriendly(board[tr][tc])) return false;
        int dr = abs(tr - fr), dc = abs(tc - fc);
        return dr <= 1 && dc <= 1 && (dr + dc > 0);
    }
};