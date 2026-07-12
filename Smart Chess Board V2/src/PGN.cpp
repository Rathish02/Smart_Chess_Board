#include "PGN.h"
#include "ChessBoard.h"
#include "MoveValidator.h"
#include "CheckDetector.h"

/** Convert board piece to PGN piece letter */
char getPGNPiece(char piece)
{
    switch(toupper(piece))
    {
        case 'P':
            return '\0';        // Pawn has no symbol

        case 'N':
            return 'N';

        case 'B':
            return 'B';

        case 'R':
            return 'R';

        case 'Q':
            return 'Q';

        case 'K':
            return 'K';
    }

    return '?';
}

/** Generate PGN notation */
String generatePGN( char piece, int fromRow, int fromCol, int toRow, int toCol, bool capture)
{
    String notation = "";

    char p = getPGNPiece(piece);

    //-----------------------------------
    // Pawn move
    //-----------------------------------
    if(toupper(piece) == 'P')
    {
        if(capture)
        {
            notation += (char)('a' + fromCol);

            notation += "x";
        }

        notation += squareName(toRow,toCol);
    }

    //-----------------------------------
    // Piece move
    //-----------------------------------
    else
    {
        notation += p;

        if(capture)
            notation += "x";

        notation += squareName(toRow,toCol);
    }

    bool movedByWhite = isWhitePiece(piece);
    bool opponentWhite = !movedByWhite;

    if(kingInCheck(board,opponentWhite))
   {
        Serial.print("Check ");
        if(checkMate(board,opponentWhite))
        {
            notation += "#";
        }
        else
        {
            notation += "+";
        }
    }

    return notation;
}