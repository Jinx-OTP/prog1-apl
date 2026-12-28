#ifndef MATCH_HEADER
#define MATCH_HEADER

#include <stdbool.h>

#include "array.h"

typedef enum MatchType {
    SINGLE = 1, DOUBLE
} MatchType;

typedef struct MatchSet {
    int homePoints;
    int guestPoints;
} MatchSet;

typedef struct DoublePlayers {
    int playerOneID;
    int playerTwoID;
} DoublePlayers;

typedef union MatchPlayers {
    int playerId;
    DoublePlayers* doublePlayers;
} MatchPlayers;

typedef struct Match {
    int id;
    MatchType type;
    MatchPlayers home;
    MatchPlayers guest;
    Array* sets;
} Match;

void printMatch(Match* match);

#endif
