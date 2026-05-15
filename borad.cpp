#include "Header1.h"
#include <iostream>
using namespace std;

Board::Board() { clearGrid(); }
Board::~Board() { freeAll(); }

void Board::clearGrid()
{
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            grid[i][j] = nullptr;
}

bool Board::findKing(Color c, int& kr, int& kc) const
{
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            if (grid[i][j] &&
                grid[i][j]->getColor() == c &&
                grid[i][j]->getType() == 'K')
            {
                kr = i; kc = j; return true;
            }
    return false;
}

void Board::freeAll()
{
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
        {
            delete grid[i][j];
            grid[i][j] = nullptr;
        }
}

void Board::initialize()
{
    freeAll();

    grid[0][0] = new Rook(BLACK);
    grid[0][1] = new Knight(BLACK);
    grid[0][2] = new Bishop(BLACK);
    grid[0][3] = new Queen(BLACK);
    grid[0][4] = new King(BLACK);
    grid[0][5] = new Bishop(BLACK);
    grid[0][6] = new Knight(BLACK);
    grid[0][7] = new Rook(BLACK);
    for (int j = 0; j < 8; j++) grid[1][j] = new Pawn(BLACK);

    for (int j = 0; j < 8; j++) grid[6][j] = new Pawn(WHITE);
    grid[7][0] = new Rook(WHITE);
    grid[7][1] = new Knight(WHITE);
    grid[7][2] = new Bishop(WHITE);
    grid[7][3] = new Queen(WHITE);
    grid[7][4] = new King(WHITE);
    grid[7][5] = new Bishop(WHITE);
    grid[7][6] = new Knight(WHITE);
    grid[7][7] = new Rook(WHITE);
}

Piece* Board::getPiece(int r, int c) const { return grid[r][c]; }

void Board::display() const
{
    cout << "\n     a    b    c    d    e    f    g    h\n";
    cout << "   +----+----+----+----+----+----+----+----+\n";
    for (int i = 0; i < 8; i++)
    {
        cout << " " << (8 - i) << " |";
        for (int j = 0; j < 8; j++)
        {
            bool dark = (i + j) % 2 != 0;
            if (grid[i][j])
                cout << " " << grid[i][j]->getSymbol() << "  |";
            else
                cout << (dark ? " .  |" : "    |");
        }
        cout << " " << (8 - i) << "\n";
        cout << "   +----+----+----+----+----+----+----+----+\n";
    }
    cout << "     a    b    c    d    e    f    g    h\n\n";
}

bool Board::isInCheck(Color c)
{
    int kr, kc;
    if (!findKing(c, kr, kc)) return false;

    Color enemy = (c == WHITE) ? BLACK : WHITE;
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            if (grid[i][j] && grid[i][j]->getColor() == enemy)
                if (grid[i][j]->isValidMove(i, j, kr, kc, grid))
                    return true;
    return false;
}

bool Board::wouldLeaveInCheck(int fr, int fc, int tr, int tc, Color c)
{
    Piece* captured = grid[tr][tc];
    Piece* mover = grid[fr][fc];

    grid[tr][tc] = mover;
    grid[fr][fc] = nullptr;

    bool inCheck = isInCheck(c);

    grid[fr][fc] = mover;
    grid[tr][tc] = captured;

    return inCheck;
}

int Board::movePiece(int fr, int fc, int tr, int tc)
{
    Piece* piece = grid[fr][fc];
    if (!piece)                                         return 0;
    if (tr < 0 || tr > 7 || tc < 0 || tc > 7)         return 0;
    if (!piece->isValidMove(fr, fc, tr, tc, grid))     return 0;
    if (wouldLeaveInCheck(fr, fc, tr, tc,
        piece->getColor()))          return 0;

    delete grid[tr][tc];
    grid[tr][tc] = piece;
    grid[fr][fc] = nullptr;

    if (piece->getType() == 'P')
    {
        Color pc = piece->getColor();
        if ((pc == WHITE && tr == 0) || (pc == BLACK && tr == 7))
        {
            delete grid[tr][tc];
            grid[tr][tc] = new Queen(pc);
            return 2;
        }
    }
    return 1;
}

bool Board::hasLegalMoves(Color c)
{
    for (int fr = 0; fr < 8; fr++)
        for (int fc = 0; fc < 8; fc++)
        {
            Piece* p = grid[fr][fc];
            if (!p || p->getColor() != c) continue;
            for (int tr = 0; tr < 8; tr++)
                for (int tc = 0; tc < 8; tc++)
                {
                    if (!p->isValidMove(fr, fc, tr, tc, grid)) continue;
                    if (!wouldLeaveInCheck(fr, fc, tr, tc, c))  return true;
                }
        }
    return false;
}