#include "CheckDetector.h"
#include "MoveValidator.h"
#include "ChessBoard.h"
#include "GameStatus.h"

/* Used to find the position of the king    */
void findKing(char board[8][8],bool whiteKing,int &kingRow,int &kingCol)
{
    char king = whiteKing ? 'K' : 'k';

    for(int r=0;r<8;r++)
    {
        for(int c=0;c<8;c++)
        {
            if(board[r][c]==king)
            {
                kingRow=r;
                kingCol=c;
                return;
            }
        }
    }
}

/* Checks if the king is in check */
bool kingInCheck(char board[8][8],bool whiteKing)
{
    int kingRow;
    int kingCol;

    findKing( board, whiteKing, kingRow, kingCol);
    Serial.println("King Position : " + String(kingRow) + "," + String(kingCol));
    if(whiteKing)
    {
        return squareUnderAttack(board,kingRow,kingCol,false);
    }
    else
    {
        return squareUnderAttack( board, kingRow, kingCol, true);
    }
}

/* Checks if a square is under attack */
bool squareUnderAttack(char board[8][8],int row,int col,bool attackedByWhite)
{
    for(int r=0;r<8;r++)
    {
        for(int c=0;c<8;c++)
        {
            char piece = board[r][c];

            if(piece == ' ')
                continue;

            if(attackedByWhite)
            {
                if(!isWhitePiece(piece))
                    continue;
            }
            else
            {
                if(!isBlackPiece(piece))
                    continue;
            }

            if(validateMove(board,r,c,row,col))
            {
                Serial.println("Y");
                return true;
            }
        }
    }

    return false;
}

/* Checks if the king is safe after making a move */
bool kingSafeAfterMove(char board[8][8],int fromRow,int fromCol,int toRow,int toCol)
{
    char piece = board[fromRow][fromCol];

    char capturedPiece = board[toRow][toCol];

    bool whitePiece = isWhitePiece(piece);

    //--------------------------------
    // Make move temporarily
    //--------------------------------

    board[toRow][toCol] = piece;

    board[fromRow][fromCol] = ' ';

    whiteToMove = !whiteToMove;
    //--------------------------------
    // Check king
    //--------------------------------

    bool safe = !kingInCheck(board,whitePiece);

    //--------------------------------
    // Undo move
    //--------------------------------

    board[fromRow][fromCol] = piece;

    board[toRow][toCol] = capturedPiece;

    whiteToMove = !whiteToMove;
    return safe;
}

/** Checks if the game is in checkmate */
bool checkMate(char board[8][8],bool whitePlayer)
{
    //--------------------------------
    // Not even in check
    //--------------------------------

    if(!kingInCheck(board,whitePlayer))
    {
        return false;
    }

    //--------------------------------
    // Search all legal moves
    //--------------------------------

    for(int r=0;r<8;r++)
    {
        for(int c=0;c<8;c++)
        {
            char piece = board[r][c];

            if(piece == ' ')
                continue;

            if(whitePlayer)
            {
                if(!isWhitePiece(piece))
                    continue;
            }
            else
            {
                if(!isBlackPiece(piece))
                    continue;
            }

            //--------------------------------
            // Try all destination squares
            //--------------------------------

            for(int tr=0;tr<8;tr++)
            {
                for(int tc=0;tc<8;tc++)
                {
                    if(validateMove(board,r,c,tr,tc))
                    {
                        if(kingSafeAfterMove( board, r, c, tr, tc))
                        {
                            return false;
                        }
                    }
                }
            }
        }
    }

    //--------------------------------
    // No escape found
    //--------------------------------

    if(whitePlayer)
    {
        gameResult = GameResult::BLACK_WINS;
        gameEndReason = GameEndReason::CHECKMATE;
    }
    else
    {
        gameResult = GameResult::WHITE_WINS;
        gameEndReason = GameEndReason::CHECKMATE;
    }
    return true;
}