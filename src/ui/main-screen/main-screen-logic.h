#ifndef MAIN_SCREEN_LOGIC_HEADER
#define MAIN_SCREEN_LOGIC_HEADER

#include "../screen-utils.h"
#include "../../models/context.h"
#include "../../models/team.h"

typedef struct TeamWithResults {
    Team* team;
    TeamResults* results;
} TeamWithResults;

struct Array* getOrderedTeams(Context* context);
void handleUserInput(Context* context);

#endif
