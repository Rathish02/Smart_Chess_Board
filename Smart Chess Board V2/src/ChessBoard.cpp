#include "ChessBoard.h"
#include "PGN.h"
#include "MoveValidator.h"
#include "CheckDetector.h"

char board[8][8];
bool whiteToMove = true;
uint32_t moveCounter = 0;

LastMove lastMove;
String moveHistory[200];
int moveCount = 0;

bool whiteKingMoved = false;
bool blackKingMoved = false;

bool whiteKingsideRookMoved = false;
bool whiteQueensideRookMoved = false;

bool blackKingsideRookMoved = false;
bool blackQueensideRookMoved = false;

/* Initialize chess board  with starting position */
void initBoard()
{
    char initialBoard[8][8] =
    {
        {'r','n','b','q','k','b','n','r'},
        {'p','p','p','p','p','p','p','p'},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {'P','P','P','P','P','P','P','P'},
        {'R','N','B','Q','K','B','N','R'}
    };

    memcpy(board, initialBoard, sizeof(board));

    memset(moveHistory, 0, sizeof(moveHistory));
    moveCount = 0;

    whiteKingMoved = false;
    blackKingMoved = false;

    whiteKingsideRookMoved = false;
    whiteQueensideRookMoved = false;

    blackKingsideRookMoved = false;
    blackQueensideRookMoved = false;

    whiteToMove = true;
}

/** Convert row,column to square name */
String squareName(int row, int col)
{
    String square = "";

    square += (char)('a' + col);

    square += (char)('8' - row);

    return square;
}

/* update the executed move in the initialized board and also record the move */
void movePiece(String move)
{
    String pgn = "";
    
    if(move.length() != 4)
        return;

    /* Parse move coordinates */
    int fromCol = move[0] - 'a';
    int fromRow = '8' - move[1];

    int toCol = move[2] - 'a';
    int toRow = '8' - move[3];

    char piece = board[fromRow][fromCol];

    /* Validate piece selection */
    if(piece == ' ')
        return;

    bool capture = (board[toRow][toCol] != ' ');

    if(!validateTurn(fromRow,fromCol))
    {
        Serial.println("Not your Move");

        return;
    }

    /* Validate the move */
    if(!validateMove(board,fromRow,fromCol,toRow,toCol))
    {
         Serial.println("Illegal Move");

        return;
    }

    /* Check if the move leaves the king in check */
    if(!kingSafeAfterMove(board,fromRow,fromCol,toRow,toCol))
    {
        Serial.println("Move leaves king in check");

        return;
    }


    /* Update move flags for castling */
    if(piece=='K')
        whiteKingMoved=true;

    if(piece=='k')
        blackKingMoved=true;

    if(fromRow==7 && fromCol==0)
        whiteQueensideRookMoved=true;

    if(fromRow==7 && fromCol==7)
        whiteKingsideRookMoved=true;

    if(fromRow==0 && fromCol==0)
        blackQueensideRookMoved=true;

    if(fromRow==0 && fromCol==7)
        blackKingsideRookMoved=true;

    /* Update the board */
    board[fromRow][fromCol] = ' ';
    board[toRow][toCol] = piece;

    /** Generate PGN notation */
    if(!CastleInProgress)
    {
        pgn = generatePGN(piece, fromRow, fromCol, toRow, toCol, capture);
        moveHistory[moveCount++] = pgn;
    }

    CastleInProgress = false;

    /* Update turn */
    whiteToMove = !whiteToMove;

    lastMove.fromRow = fromRow;
    lastMove.fromCol = fromCol;

    lastMove.toRow = toRow;
    lastMove.toCol = toCol;

    moveCounter++;
    
    Serial.print("Move Executed : ");
    Serial.println(pgn);
}

/** Convert board into JSON string */
String boardToJSON()
{
    String json = "{";

    //------------------------------------------------------
    // Board
    //------------------------------------------------------

    json += "\"board\":[";

    for(int r = 0; r < 8; r++)
    {
        json += "[";

        for(int c = 0; c < 8; c++)
        {
            json += "\"";
            json += board[r][c];
            json += "\"";

            if(c < 7)
                json += ",";
        }

        json += "]";

        if(r < 7)
            json += ",";
    }

    json += "]";

    //------------------------------------------------------
    // Last Move
    //------------------------------------------------------

    json += ",\"lastMove\":{";

    json += "\"fromRow\":" + String(lastMove.fromRow) + ",";
    json += "\"fromCol\":" + String(lastMove.fromCol) + ",";
    json += "\"toRow\":"   + String(lastMove.toRow)   + ",";
    json += "\"toCol\":"   + String(lastMove.toCol);

    json += "}";

    //------------------------------------------------------

    json += "}";

    return json;
}

/** Convert move history into JSON string */
String moveHistoryToJSON()
{
    String json = "[";

    for(int i=0;i<moveCount;i++)
    {
        json += "\"";

        json += moveHistory[i];

        json += "\"";

        if(i < moveCount-1)
            json += ",";
    }

    json += "]";

    return json;
}