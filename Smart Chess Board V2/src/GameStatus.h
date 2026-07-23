#ifndef GAMESTATUS_H
#define GAMESTATUS_H

#include <Arduino.h>

enum class GameResult
{
    ONGOING,
    WHITE_WINS,
    BLACK_WINS,
    DRAW
};

enum class GameEndReason
{
    NONE,
    CHECKMATE,
    STALEMATE,
    RESIGNATION,
    TIMEOUT,
    INSUFFICIENT_MATERIAL,
    THREEFOLD_REPETITION,
    FIFTY_MOVE_RULE
};

extern GameResult gameResult;
extern GameEndReason gameEndReason;

String gameStatusToJSON();

#endif