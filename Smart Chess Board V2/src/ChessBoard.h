#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include <Arduino.h>

struct LastMove
{
    int fromRow = -1;
    int fromCol = -1;
    int toRow = -1;
    int toCol = -1;
};

extern char board[8][8];
extern bool whiteToMove;
extern String moveHistory[200];
extern int moveCount;
extern bool whiteKingMoved;
extern bool blackKingMoved;
extern uint32_t moveCounter;

extern bool whiteKingsideRookMoved;
extern bool whiteQueensideRookMoved;

extern bool blackKingsideRookMoved;
extern bool blackQueensideRookMoved;

extern LastMove lastMove;
// Initialize chess board
void initBoard();

// Execute move such as "e2e4"
void movePiece(String move);

// Convert row,column to square name
String squareName(int row, int col);

// Convert board into JSON string
String boardToJSON();

// Convert move history into JSON string
String moveHistoryToJSON();

#endif