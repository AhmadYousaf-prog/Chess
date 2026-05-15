
#pragma once
#include "Header.h"

class Board
{
    Piece* grid[8][8];

    void clearGrid();
    bool findKing(Color c, int& kr, int& kc) const;

public:
    Board();
    ~Board();

    void   freeAll();
    void   initialize();
    Piece* getPiece(int r, int c) const;
    void   display() const;
    bool   isInCheck(Color c);
    bool   wouldLeaveInCheck(int fr, int fc, int tr, int tc, Color c);
    int    movePiece(int fr, int fc, int tr, int tc);
    bool   hasLegalMoves(Color c);
};