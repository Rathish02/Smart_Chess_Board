#include "UART_Command.h"
#include "ChessBoard.h"

String serialCommand = "";

bool readMove(String &move)
{
    while (Serial.available())
    {
        char ch = Serial.read();

        if (ch == '\n')
        {
            serialCommand.trim();

            if (serialCommand.length() == 4)
            {
                move = serialCommand;
                serialCommand = "";

                return true;
            }
            if(serialCommand[0] == '$')
            {
                initBoard();
                Serial.println("Board Reset");
            }

            serialCommand = "";
        }
        else
        {
            serialCommand += ch;
        }
    }

    return false;
}