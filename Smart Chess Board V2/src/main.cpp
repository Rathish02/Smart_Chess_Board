#include <Arduino.h>

#include "ChessBoard.h"
#include "WebPage.h"
#include "UART_Command.h"

void setup()
{
    Serial.begin(115200);

    initBoard();

    setupWebServer();
}

void loop()
{
    String move;

    if(readMove(move))
    {
        movePiece(move);
    }

    server.handleClient();
}