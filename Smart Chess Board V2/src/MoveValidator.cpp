#include "MoveValidator.h"
#include "CheckDetector.h"
#include "ChessBoard.h"

extern bool whiteToMove;
bool CastleInProgress = false;

/* Helper functions to check piece colors */
bool isWhitePiece(char piece)
{
    return (piece >= 'A' && piece <= 'Z');
}

bool isBlackPiece(char piece)
{
    return (piece >= 'a' && piece <= 'z');
}

/* Function to check if the path between two positions is clear */
bool isPathClear(char board[8][8],int fromRow,int fromCol,int toRow,int toCol)
{
    int rowStep =
        (toRow > fromRow) ? 1 :
        (toRow < fromRow) ? -1 : 0;

    int colStep =
        (toCol > fromCol) ? 1 :
        (toCol < fromCol) ? -1 : 0;

    int row = fromRow + rowStep;
    int col = fromCol + colStep;

    while(row != toRow || col != toCol)
    {
        if(board[row][col] != ' ')
            return false;

        row += rowStep;
        col += colStep;
    }

    return true;
}

/* Function to validate pawn moves */
bool validatePawn(char board[8][8],int fromRow,int fromCol,int toRow,int toCol)
{
    char piece = board[fromRow][fromCol];

    bool white = isWhitePiece(piece);

    int direction = white ? -1 : 1;

    //--------------------------------
    // One square move
    //--------------------------------

    if(toCol == fromCol)
    {
        if(toRow == fromRow + direction)
        {
            if(board[toRow][toCol] == ' ')
                return true;
        }
    }

    //--------------------------------
    // Two square move
    //--------------------------------

    if(toCol == fromCol)
    {
        if(white && fromRow == 6)
        {
            if(toRow == 4)
            {
                if(board[5][fromCol] == ' ' &&
                   board[4][fromCol] == ' ')
                    return true;
            }
        }

        if(!white && fromRow == 1)
        {
            if(toRow == 3)
            {
                if(board[2][fromCol] == ' ' &&
                   board[3][fromCol] == ' ')
                    return true;
            }
        }
    }

    //--------------------------------
    // Capture
    //--------------------------------

    if(abs(toCol-fromCol)==1)
    {
        if(toRow == fromRow + direction)
        {
            if(board[toRow][toCol] != ' ')
                return true;
        }
    }

    return false;
}

/* Function to validate knight moves */
bool validateKnight(int fromRow,int fromCol,int toRow,int toCol)
{
    int rowDiff = abs(toRow-fromRow);
    int colDiff = abs(toCol-fromCol);

    return ((rowDiff==2 && colDiff==1) ||
            (rowDiff==1 && colDiff==2));
}

/* Function to validate bishop moves */
bool validateBishop(char board[8][8],int fromRow,int fromCol,int toRow,int toCol)
{
    int rowDiff = abs(toRow-fromRow);
    int colDiff = abs(toCol-fromCol);

    if(rowDiff != colDiff)
        return false;

    return isPathClear( board, fromRow, fromCol, toRow, toCol);
}

/* Function to validate rook moves */
bool validateRook(char board[8][8],int fromRow,int fromCol,int toRow,int toCol)
{
    if(fromRow != toRow &&
       fromCol != toCol)
        return false;

    return isPathClear( board, fromRow, fromCol, toRow, toCol);
}

/* Function to validate queen moves */
bool validateQueen(char board[8][8],int fromRow,int fromCol,int toRow,int toCol)
{
    int rowDiff = abs(toRow-fromRow);
    int colDiff = abs(toCol-fromCol);

    if(rowDiff == colDiff)
    {
        return isPathClear(board,fromRow,fromCol,toRow,toCol);
    }

    if(fromRow == toRow || fromCol == toCol)
    {
        return isPathClear(board,fromRow,fromCol,toRow,toCol);
    }

    return false;
}

/* Function to validate king moves */
bool validateKing(int fromRow,int fromCol,int toRow,int toCol)
{
    int rowDiff = abs(toRow-fromRow);
    int colDiff = abs(toCol-fromCol);

    return (rowDiff <= 1 && colDiff <= 1);
}

/** Validate castling move */
bool validateCastle(char board[8][8],int fromRow,int fromCol,int toRow,int toCol)
{
    char piece = board[fromRow][fromCol];

    //----------------------------------
    // WHITE KINGSIDE
    //----------------------------------

    if(piece=='K' && fromRow==7 && fromCol==4 && toRow==7 && toCol==6)
    {
        if(whiteKingMoved)
            return false;

        if(whiteKingsideRookMoved)
            return false;

        if(board[7][5]!=' ')
            return false;

        if(board[7][6]!=' ')
            return false;

        if(kingInCheck(board,true))
            return false;

        if(squareUnderAttack(board,7,5,false))
            return false;

        if(squareUnderAttack(board,7,6,false))
            return false;

        CastleInProgress = true;

        board[7][7]=' ';
        board[7][5]='R';
        whiteKingMoved=true;
        whiteKingsideRookMoved=true;
        moveHistory[moveCount++]="O-O";

        return true;
    }

    //----------------------------------
    // WHITE QUEENSIDE
    //----------------------------------

    if(piece=='K' && fromRow==7 && fromCol==4 && toRow==7 && toCol==2)
    {
        if(whiteKingMoved)
            return false;

        if(whiteQueensideRookMoved)
            return false;

        if(board[7][1]!=' ')
            return false;

        if(board[7][2]!=' ')
            return false;

        if(board[7][3]!=' ')
            return false;

        if(kingInCheck(board,true))
            return false;

        if(squareUnderAttack(board,7,3,false))
            return false;

        if(squareUnderAttack(board,7,2,false))
            return false;

        CastleInProgress = true;

        board[7][0]=' ';
        board[7][3]='R';
        whiteKingMoved=true;
        whiteQueensideRookMoved=true;
        moveHistory[moveCount++]="O-O-O";

        return true;
    }

    //----------------------------------
    // BLACK KINGSIDE
    //----------------------------------

    if(piece=='k' && fromRow==0 && fromCol==4 && toRow==0 && toCol==6)
    {
        if(blackKingMoved)
            return false;

        if(blackKingsideRookMoved)
            return false;

        if(board[0][5]!=' ')
            return false;

        if(board[0][6]!=' ')
            return false;

        if(kingInCheck(board,false))
            return false;

        if(squareUnderAttack(board,0,5,true))
            return false;

        if(squareUnderAttack(board,0,6,true))
            return false;

        CastleInProgress = true;

        board[0][7]=' ';
        board[0][5]='r';
        blackKingMoved=true;
        blackKingsideRookMoved=true;
        moveHistory[moveCount++]="O-O";
        
        return true;
    }

    //----------------------------------
    // BLACK QUEENSIDE
    //----------------------------------

    if(piece=='k' && fromRow==0 && fromCol==4 && toRow==0 && toCol==2)
    {
        if(blackKingMoved)
            return false;

        if(blackQueensideRookMoved)
            return false;

        if(board[0][1]!=' ')
            return false;

        if(board[0][2]!=' ')
            return false;

        if(board[0][3]!=' ')
            return false;

        if(kingInCheck(board,false))
            return false;

        if(squareUnderAttack(board,0,3,true))
            return false;

        if(squareUnderAttack(board,0,2,true))
            return false;

        CastleInProgress = true;

        board[0][0]=' ';
        board[0][3]='r';
        blackKingMoved=true;
        blackQueensideRookMoved=true;
        moveHistory[moveCount++]="O-O-O";

        return true;
    }

    return false;
}

bool validateTurn(int fromRow,int fromCol)
{
    char piece = board[fromRow][fromCol];
   //-------------------------------------
   // Check turn
   //-------------------------------------
   if(whiteToMove)
   {
       if(!isWhitePiece(piece))
       return false;
   }
   else
   {
        if(!isBlackPiece(piece))
        return false;
   }
    return true;
}
/* Function to validate a move */
bool validateMove(char board[8][8],int fromRow,int fromCol,int toRow,int toCol)
{
    char piece = board[fromRow][fromCol];
    char targetPiece = board[toRow][toCol];

    if(piece == ' ')
        return false;

    /** Check capture conditions */
    if(targetPiece != ' ')
    {
        if(isWhitePiece(piece) && isWhitePiece(targetPiece))
           return false;

        if(isBlackPiece(piece) && isBlackPiece(targetPiece))
           return false;
   }



    /* Validate castling */
    if(validateCastle(board,fromRow,fromCol,toRow,toCol))
        return true;

    /* Validate piece-specific moves */
    switch(toupper(piece))
    {
        case 'P':
            return validatePawn(board,fromRow,fromCol,toRow,toCol);

        case 'N':
            return validateKnight(fromRow,fromCol,toRow,toCol);

        case 'B':
            return validateBishop(board,fromRow,fromCol,toRow,toCol);

        case 'R':
            return validateRook(board,fromRow,fromCol,toRow,toCol);

        case 'Q':
            return validateQueen(board,fromRow,fromCol,toRow,toCol);

        case 'K':
            return validateKing(fromRow,fromCol,toRow,toCol);
    }

   
    return false;
}

