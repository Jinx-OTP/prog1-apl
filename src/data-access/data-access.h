#ifndef DATA_ACCESS_HEADER
#define DATA_ACCESS_HEADER

#include "../models/data.h"
#include "../models/context.h"
#include "../models/game.h"
#include "../models/match.h"
#include "../models/array.h"
#include "../models/player.h"
#include "../models/team.h"

void loadAllData(Context* context);

Game* findGameByID(Context* context, const int id);
Match* findMatchByID(Context* context, int id);
Player* findPlayerByID(Context* context, int id);
Team* findTeamByID(Context* context, int id);

Array* findGamesByTeamID(Context* context, int teamID);
Array* findMatchesOfGame(Context* context, Game* game);
Game* findGameOfMatch(Context* context, Match* match);
Array* findSingleMatchesByPlayerID(Context* context, int id);
Array* findDoubleMatchesByPlayerID(Context* context, int id);

#endif
