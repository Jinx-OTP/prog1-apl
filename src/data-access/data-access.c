#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data-access.h"

#include "../debug.h"
#include "../models/array.h"
#include "../models/context.h"
#include "../models/game.h"


void loadAllData(Context* context) {
    if (NULL != context->data) {
        DEBUG_PRINT("Tried to load data, but was already loaded!\n");
        return;
    }
    #ifdef MOCK
    #include "mock-data-loader.h"
    loadMockData(context);
    return;
    #endif
}

Game* findGameByID(Context* context, const int id) {
    int numberOfGames = array_size(context->data->games);
    for (int i_game = 0; i_game < numberOfGames; ++i_game) {
        Game* game = array_get(context->data->games, i_game);
        if (id == game->id) {
            return game;
        }
    }
    return NULL;
}

Match* findMatchByID(Context* context, const int id) {
    int numberOfMatches = array_size(context->data->matches);
    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        Match* match = array_get(context->data->matches, i_match);
        if (id == match->id) {
            return match;
        }
    }
    return NULL;
}

Player* findPlayerByID(Context* context, int id) {
    int numberOfPlayers = array_size(context->data->players);
    for (int i_player = 0; i_player < numberOfPlayers; ++i_player) {
        Player* player = array_get(context->data->players, i_player);
        if (id == player->id) {
            return player;
        }
    }
    return NULL;
}

Team* findTeamByID(Context* context, int id) {
    int numberOfTeams = array_size(context->data->teams);
    for (int i_team = 0; i_team < numberOfTeams; ++i_team) {
        Team* team = array_get(context->data->teams, i_team);
        if (id == team->id) {
            return team;
        }
    }
    return NULL;
}


Array* findGamesByTeamID(Context* context, int teamID) {
    Array* result = array_create();
    int numberOfGames = array_size(context->data->games);
    for (int i_game = 0; i_game < numberOfGames; ++i_game) {
        Game* game = array_get(context->data->games, i_game);
        if (teamID == game->homeTeamID || teamID == game->guestTeamID) {
            array_add(result, game);
        }
    }
    return result;
}

Array* findMatchesOfGame(Context* context, Game* game) {
    Array* result = array_create();
    if (NULL == game) {
        DEBUG_PRINT("findMatchesOfGame: NULL game passed!\n");
        return result;
    }
    int numberOfMatches = array_size(game->matchIDs);
    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        int matchID = *(int*) array_get(game->matchIDs, i_match);
        Match* match = findMatchByID(context, matchID);
        array_add(result, match);
    }
    return result;
}

Game* findGameOfMatch(Context* context, Match* match) {
    Array* games = context->data->games;
    int numberOfGames = array_size(games);
    for (int i_game = 0; i_game < numberOfGames; ++i_game) {
        Game* game = array_get(games, i_game);
        int numberOfMatches = array_size(game->matchIDs);
        for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
            Match* gameMatch = array_get(game->matchIDs, i_match);
            if (match->id == gameMatch->id) {
                return game;
            }
        }
    }
    return NULL;
}

Array* findSingleMatchesByPlayerID(Context* context, int id) {
    Array* matches = context->data->matches;
    int numberOfMatches = array_size(matches);
    Array* result = array_create();
    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        Match* match = array_get(matches, i_match);
        if (DOUBLE == match->type) {
            continue;
        }
        if (id == match->home.playerId || id == match->guest.playerId) {
            array_add(result, match);
        }
    }
    return result;
}

Array* findDoubleMatchesByPlayerID(Context* context, int id) {
    Array* matches = context->data->matches;
    int numberOfMatches = array_size(matches);
    Array* result = array_create();
    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        Match* match = array_get(matches, i_match);
        if (SINGLE == match->type) {
            continue;
        }
        DoublePlayers* home = match->home.doublePlayers;
        DoublePlayers* guest = match->guest.doublePlayers;
        if (id == home->playerOneID || id == home->playerTwoID 
                || id == guest->playerOneID || id == guest->playerTwoID) {
            array_add(result, match);
        }
    }
    return result;
}
