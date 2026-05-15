#include "Header1.h"
#include <iostream>
#include <cctype>
#include <cstring>
using namespace std;

class Game
{
    Board board;
    Color currentTurn;

    bool parseInput(const char* raw, int& fr, int& fc, int& tr, int& tc)
    {
        char buf[32];
        int  len = 0;
        while (raw[len] && len < 31) { buf[len] = raw[len]; len++; }
        buf[len] = '\0';

        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r' ||
            buf[len - 1] == ' '))
            buf[--len] = '\0';

        char from[3] = { 0 }, to[3] = { 0 };

        if (len == 4)
        {
            from[0] = buf[0]; from[1] = buf[1];
            to[0] = buf[2]; to[1] = buf[3];
        }
        else if (len == 5 && buf[2] == ' ')
        {
            from[0] = buf[0]; from[1] = buf[1];
            to[0] = buf[3]; to[1] = buf[4];
        }
        else return false;

        if (!isalpha(from[0]) || !isdigit(from[1])) return false;
        if (!isalpha(to[0]) || !isdigit(to[1])) return false;

        fc = tolower(from[0]) - 'a';
        fr = 8 - (from[1] - '0');
        tc = tolower(to[0]) - 'a';
        tr = 8 - (to[1] - '0');

        return (fr >= 0 && fr < 8 && fc >= 0 && fc < 8 &&
            tr >= 0 && tr < 8 && tc >= 0 && tc < 8);
    }

    void printBanner()
    {
        cout << "\n";
        cout << "  ╔══════════════════════════════════════╗\n";
        cout << "  ║        CONSOLE CHESS  (C++ OOP)      ║\n";
        cout << "  ╠══════════════════════════════════════╣\n";
        cout << "  ║  Move format : e2 e4  or  e2e4       ║\n";
        cout << "  ║  Type  quit  to resign / exit        ║\n";
        cout << "  ╠══════════════════════════════════════╣\n";
        cout << "  ║  UPPERCASE = White  LOWERCASE = Black║\n";
        cout << "  ║  K/k=King  Q/q=Queen  R/r=Rook       ║\n";
        cout << "  ║  B/b=Bishop  N/n=Knight  P/p=Pawn    ║\n";
        cout << "  ╚══════════════════════════════════════╝\n\n";
    }

public:
    Game() : currentTurn(WHITE) {}

    void run()
    {
        printBanner();
        board.initialize();

        char input[64];

        while (true)
        {
            board.display();

            bool inCheck = board.isInCheck(currentTurn);
            bool hasLegal = board.hasLegalMoves(currentTurn);
            const char* who = (currentTurn == WHITE) ? "White" : "Black";

            if (!hasLegal)
            {
                if (inCheck)
                {
                    const char* winner = (currentTurn == WHITE) ? "Black" : "White";
                    cout << "  *** CHECKMATE! " << winner << " wins! ***\n";
                }
                else
                    cout << "  *** STALEMATE! The game is a draw. ***\n";
                break;
            }

            if (inCheck)
                cout << "  !! " << who << " is in CHECK!\n";

            cout << "  " << who << "'s move: ";
            cin.getline(input, 64);

            if (strcmp(input, "quit") == 0 ||
                strcmp(input, "exit") == 0)
            {
                cout << "  Game resigned. Goodbye!\n";
                break;
            }

            int fr, fc, tr, tc;
            if (!parseInput(input, fr, fc, tr, tc))
            {
                cout << "  Bad format. Use  e2 e4  or  e2e4.\n";
                continue;
            }

            Piece* sel = board.getPiece(fr, fc);
            if (!sel)
            {
                cout << "  No piece at that square.\n";
                continue;
            }
            if (sel->getColor() != currentTurn)
            {
                cout << "  That is not your piece.\n";
                continue;
            }

            int result = board.movePiece(fr, fc, tr, tc);
            if (result == 0)
            {
                cout << "  Illegal move - try again.\n";
                continue;
            }
            if (result == 2)
                cout << "  Pawn promoted to Queen!\n";

            Color next = (currentTurn == WHITE) ? BLACK : WHITE;
            if (board.isInCheck(next))
            {
                if (!board.hasLegalMoves(next))
                    ;
                else
                    cout << "  Check!\n";
            }

            currentTurn = next;
        }

        cout << "\n  Thanks for playing!\n";
    }
};

int main()
{
    Game chess;
    chess.run();
    return 0;
}