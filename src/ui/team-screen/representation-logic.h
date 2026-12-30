#ifndef TEAM_SCREEN_REPRESENTATION_LOGIC_HEADER
#define TEAM_SCREEN_REPRESENTATION_LOGIC_HEADER

#include "../../models/array.h"
#include "../../models/context.h"

void printHorizontalSeperator(int size);
Array* getOrderedGames(Context* context, int teamID);
Array* getOrderedPlayers(Context* context, int teamID);
void validateScreenSelection(Context* context);

#endif
