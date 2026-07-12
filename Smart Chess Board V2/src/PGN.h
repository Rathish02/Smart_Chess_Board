#ifndef PGN_H
#define PGN_H

#include <Arduino.h>

// Generate PGN notation
String generatePGN(char piece,int fromRow,int fromCol,int toRow,int toCol,bool capture);

// Convert row,col into algebraic square
String squareName(int row, int col);

// Convert board piece to PGN piece letter
char getPGNPiece(char piece);

#endif