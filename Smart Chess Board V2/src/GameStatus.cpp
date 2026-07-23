#include "GameStatus.h"

GameResult gameResult = GameResult::ONGOING;
GameEndReason gameEndReason = GameEndReason::NONE;

String gameStatusToJSON()
{
    String json = "{";

    //------------------------------------------------------
    // Game Over
    //------------------------------------------------------

    if(gameResult == GameResult::ONGOING)
    {
        json += "\"gameOver\":false";
    }
    else
    {
        json += "\"gameOver\":true";
    }

    //------------------------------------------------------
    // Winner
    //------------------------------------------------------

    json += ",\"winner\":\"";

    switch(gameResult)
    {
        case GameResult::WHITE_WINS:
            json += "White";
            break;

        case GameResult::BLACK_WINS:
            json += "Black";
            break;

        case GameResult::DRAW:
            json += "Draw";
            break;

        default:
            json += "";
            break;
    }

    json += "\"";

    //------------------------------------------------------
    // Reason
    //------------------------------------------------------

    json += ",\"reason\":\"";

    switch(gameEndReason)
    {
        case GameEndReason::CHECKMATE:
            json += "Checkmate";
            break;

        case GameEndReason::STALEMATE:
            json += "Stalemate";
            break;

        case GameEndReason::RESIGNATION:
            json += "Resignation";
            break;

        case GameEndReason::TIMEOUT:
            json += "Timeout";
            break;

        case GameEndReason::INSUFFICIENT_MATERIAL:
            json += "Insufficient Material";
            break;

        case GameEndReason::THREEFOLD_REPETITION:
            json += "Threefold Repetition";
            break;

        case GameEndReason::FIFTY_MOVE_RULE:
            json += "50 Move Rule";
            break;

        default:
            json += "";
            break;
    }

    json += "\"";

    json += "}";

    return json;
}