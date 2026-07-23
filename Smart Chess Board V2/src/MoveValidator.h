#ifndef MOVEVALIDATOR_H
#define MOVEVALIDATOR_H

#include <Arduino.h>

extern bool CastleInProgress;

bool validateMove(
        char board[8][8],
        int fromRow,
        int fromCol,
        int toRow,
        int toCol);
bool isBlackPiece(char piece);  
bool isWhitePiece(char piece);
bool validateTurn(int fromRow,int fromCol);
#endif