#ifndef CHECKDETECTOR_H
#define CHECKDETECTOR_H

bool squareUnderAttack(
        char board[8][8],
        int row,
        int col,
        bool attackedByWhite);

bool kingInCheck(
        char board[8][8],
        bool whiteKing);

bool kingSafeAfterMove(
        char board[8][8],
        int fromRow,
        int fromCol,
        int toRow,
        int toCol);

bool checkMate(
        char board[8][8],
        bool whitePlayer);

#endif