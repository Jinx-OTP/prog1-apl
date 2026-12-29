#include <stdio.h>
#include <stdlib.h>

#include "team-screen.h"
#include "../../debug.h"
#include "../../data-access/data-access.h"
#include "../../models/array.h"
#include "../../models/entity-types.h"
#include "../../models/player.h"

static enum PairCross {
    UPPER,
    MIDDLE,
    LOWER
} PairCross;

static struct PlayerResults {
    int totalGamesWon;
    int totalGamesLost;
    
    int upperPairCrossGamesWon;
    int upperPairCrossGamesLost;

    int middlePairCrossGamesWon;
    int middlePairCrossGamesLost;

    int lowerPairCrossGamesWon;
    int lowerPairCrossGamesLost;
} PlayerResults;

static struct PlayerWithResults {
    Player* player;
    struct PlayerResults* results;
} PlayerWithResults;

static void validateScreenSelection(Context* context);
static Array* getOrderedPlayers(Context* context, int teamID);
static bool isPlayerInResults(Array* results, int playerID);
static void addPlayerEntry(Context* context, Array* results, int playerID);
static void calculateGameResults(Context* context, Array* result, Game* game, const int teamID);
static void calculatePairCrossResults(Context* context, Array* results, Game* game, 
        bool isHomeTeam, enum PairCross pairCross);
static struct PlayerWithResults* findPlayerEntry(Array* results, int playerID);

void runTeamScreen(Context* context) {
    validateScreenSelection(context);

    int teamID = context->screenSelection->id;
    Team* team = findTeamByID(context, teamID);
    Array* orderedPlayers = getOrderedPlayers(context, teamID);
    DEBUG_PRINT("Number of Players: %d\n", array_size(orderedPlayers));

    printf("Team Screen works!\n");
    exit(EXIT_SUCCESS);
}

static void validateScreenSelection(Context* context) {
    if (TEAM != context->screenSelection->entityType) {
        printf("Team Screen called with invalid entity type: %d\n", 
                context->screenSelection->entityType);
        exit(EXIT_FAILURE);
    }

    int teamID = context->screenSelection->id;
    Team* team = findTeamByID(context, teamID);

    if (NULL == team) {
        printf("Invalid team id to run team screen: %d\n", teamID);
        exit(EXIT_FAILURE);
    }
}

static Array* getOrderedPlayers(Context* context, int teamID) {
    Array* games = findGamesByTeamID(context, teamID);
    int numberOfGames = array_size(games);
    Array* results = array_create();
    time_t currentTime = time(NULL);
    for (int i_game = 0; i_game < numberOfGames; ++i_game) {
        Game* game = array_get(games, i_game);
        if (currentTime < game->dateTime) {
            continue;
        }
        calculateGameResults(context, results, game, teamID);
    }
    // TODO: order players
    return results;
}

static void calculateGameResults(Context* context, Array* result, Game* game, const int teamID) {
    DEBUG_PRINT("calculateGameResults id: %d\n", game->id);
    bool isHomeTeam = (teamID == game->homeTeamID);
    int numberOfPlayers = array_size(game->homePlayerIDs);
    for (int i_player = 0; i_player < numberOfPlayers; ++i_player) {
        int playerID;
        if (isHomeTeam) {
            playerID = *(int*) array_get(game->homePlayerIDs, i_player);
        } else {
            playerID = *(int*) array_get(game->guestPlayerIDs, i_player);
        }
        DEBUG_PRINT("Player ID: %d\n", playerID);
        addPlayerEntry(context, result, playerID);
    }
    DEBUG_PRINT("Players added.\n");
    calculatePairCrossResults(context, result, game, isHomeTeam, UPPER);
    calculatePairCrossResults(context, result, game, isHomeTeam, MIDDLE);
    calculatePairCrossResults(context, result, game, isHomeTeam, LOWER);
    DEBUG_PRINT("Paircrosses calculated!\n");
}

static void calculatePairCrossResults(Context* context, Array* results, Game* game, 
        bool isHomeTeam, enum PairCross pairCross) {
    int matchIndexes[3][4] = {{3, 4, 9, 10},
                              {5, 6, 11, 12},
                              {7, 8, 13, 14}};

    for (int i_match = 0; i_match < 4; ++i_match) {
        int matchIndex = matchIndexes[pairCross][i_match];
        int matchID = *(int*) array_get(game->matchIDs, matchIndex);
        Match* match = findMatchByID(context, matchID);
        DEBUG_PRINT("Match: %d\n", match->id);
        int numberOfSets = array_size(match->sets);
        int setsWon = 0;
        int setsLost = 0;
        for (int i_set = 0; i_set < numberOfSets; ++i_set) {
            MatchSet* set = array_get(match->sets, i_set);
            if (isHomeTeam) {
                (set->homePoints > set->guestPoints) ? ++setsWon : ++setsLost;
            } else {
                (set->guestPoints > set->homePoints) ? ++setsWon : ++setsLost;
            }
        }
        DEBUG_PRINT("calculated sets: %d won, %d lost\n", setsWon, setsLost);
        struct PlayerWithResults* entry;
        if (isHomeTeam) {
            entry = findPlayerEntry(results, match->home.playerId);
            DEBUG_PRINT("Match player id home: %d\n", match->home.playerId);    
        } else {
            entry = findPlayerEntry(results, match->guest.playerId);
            DEBUG_PRINT("Match player id guest: %d\n", match->guest.playerId);
        }
        DEBUG_PRINT("Is entry results null: %d\n", NULL == entry);
        if (setsWon > setsLost) {
            ++entry->results->totalGamesWon;
            if (UPPER == pairCross) {
                ++entry->results->upperPairCrossGamesWon;
            } else if (MIDDLE == pairCross) {
                ++entry->results->middlePairCrossGamesWon;
            } else {
                ++entry->results->lowerPairCrossGamesWon;
            }
        } else {
            ++entry->results->totalGamesLost;
            if (UPPER == pairCross) {
                ++entry->results->upperPairCrossGamesLost;
            } else if (MIDDLE == pairCross) {
                ++entry->results->middlePairCrossGamesLost;
            } else {
                ++entry->results->lowerPairCrossGamesLost;
            }
        }
    }    
}

static void addPlayerEntry(Context* context, Array* results, int playerID) {
    if (isPlayerInResults(results, playerID)) {
        return;
    }
    DEBUG_PRINT("Player id: %d not found.\n", playerID);
    struct PlayerWithResults* entity = malloc(sizeof(struct PlayerWithResults));
    entity->player = findPlayerByID(context, playerID);
    entity->results = calloc(1, sizeof(struct PlayerResults));
    DEBUG_PRINT("Is added player NULL: %d\n", NULL == entity->player);
    array_add(results, entity);
}

static bool isPlayerInResults(Array* results, const int playerID) {
    int numberOfEntries = array_size(results);
    DEBUG_PRINT("Number of entries: %d\n", numberOfEntries);
    for (int i_entry = 0; i_entry < numberOfEntries; ++i_entry) {
        struct PlayerWithResults* entry = array_get(results, i_entry);
        if (playerID == entry->player->id) {
            return true;
        }
    }
    return false;
}

static struct PlayerWithResults* findPlayerEntry(Array* results, int playerID) {
    int numberOfEntries = array_size(results);
    DEBUG_PRINT("number of entries in findPlayerEntry: %d\n", numberOfEntries);
    for (int i_entry = 0; i_entry < numberOfEntries; ++i_entry) {
        struct PlayerWithResults* entry = array_get(results, i_entry);
        DEBUG_PRINT("entry player id: %d\n", entry->player->id);
        if (playerID == entry->player->id) {
            return entry;
        }
    }
    return NULL;
}
