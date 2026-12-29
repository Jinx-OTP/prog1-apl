#ifndef MAIN_SCREEN_LOGIC_HEADER
#define MAIN_SCREEN_LOGIC_HEADER

#include "../../models/context.h"
#include "../../models/team.h"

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

typedef struct TeamWithResults {
    Team* team;
    TeamResults* results;
} TeamWithResults;

struct Array* getOrderedTeams(Context* context);
void handleUserInput(Context* context);

#endif
