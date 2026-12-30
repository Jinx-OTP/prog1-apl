#ifndef SCREEN_UTILS_HEADER
#define SCREEN_UTILS_HEADER

#include "../models/context.h"
#include "../models/game.h"
#include "../models/match.h"

typedef struct TeamResults {
    int pointsWon;
    int pointsLost;
    int setsWon;
    int setsLost;
    int matchesWon;
    int matchesLost;
    int gamesWon;
    int gamesLost;
} TeamResults;

void calculateGameResult(Context* context, TeamResults* result, Game* game, bool isHomeTeam);
void calculateMatchResult(Context* context, TeamResults* result, Match* match, bool isHomeTeam);
bool startsWith(char* start, char* string);
void printHorizontalSeperator(int size);

#endif
