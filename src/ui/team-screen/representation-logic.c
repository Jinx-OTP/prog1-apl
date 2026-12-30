#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "team-screen.h"
#include "input-handler.h"
#include "../screen-utils.h"
#include "../../debug.h"
#include "../../data-access/data-access.h"
#include "../../models/array.h"
#include "../../models/player.h"

typedef enum PairCross {
    UPPER,
    MIDDLE,
    LOWER
} PairCross;

typedef struct PlayerResults {
    int totalGamesWon;
    int totalGamesLost;
    
    int upperPairCrossGamesWon;
    int upperPairCrossGamesLost;
    
    int middlePairCrossGamesWon;
    int middlePairCrossGamesLost;
    
    int lowerPairCrossGamesWon;
    int lowerPairCrossGamesLost;
} PlayerResults;

typedef struct PlayerWithResults {
    Player* player;
    PlayerResults* results;
} PlayerWithResults;

static void calculatePlayerGameResults(Context* context, Array* result, Game* game, const int teamID);
static void calculatePairCrossResults(Context* context, Array* results, Game* game, 
        bool isHomeTeam, PairCross pairCross);
static void addPlayerEntry(Context* context, Array* results, int playerID);
static PlayerWithResults* findPlayerEntry(Array* results, int playerID);
static bool isPlayerInResults(Array* results, const int playerID);

void printHorizontalSeperator(int size) {
    for (int i = 0; i < size; ++i) {
        printf("-");
    }
    printf("\n");
}

static int compareGamesByDate(const void* first, const void* second) {
    const Game* game1 = *(const Game**) first;
    const Game* game2 = *(const Game**) second;

    if (game1->dateTime < game2->dateTime) {
        return -1;
    }
    return 1;
}

Array* getOrderedGames(Context* context, int teamID) {
    Array* games = findGamesByTeamID(context, teamID);
    int numberOfGames = array_size(games);
    Game* copy[numberOfGames];
    for (int i_game = 0; i_game < numberOfGames; ++i_game) {
        copy[i_game] = array_get(games, i_game);
    }
    array_delete(games);

    qsort(copy, numberOfGames, sizeof(Game*), compareGamesByDate);

    games = array_create();
    for (int i_game = 0; i_game < numberOfGames; ++i_game) {
        array_add(games, copy[i_game]);
    } 

    return games;
}

static int compareEntries(const void* first, const void* second) {
    const PlayerWithResults* entry1 = *(const PlayerWithResults**) first;
    const PlayerWithResults* entry2 = *(const PlayerWithResults**) second;

    int firstUpperPaircrossGames = entry1->results->upperPairCrossGamesWon + 
            entry1->results->upperPairCrossGamesLost;
    int secondUpperPaircrossGames = entry2->results->upperPairCrossGamesWon + 
            entry2->results->upperPairCrossGamesLost;
    if (firstUpperPaircrossGames > secondUpperPaircrossGames) {
        return - 1;
    } else if (firstUpperPaircrossGames < secondUpperPaircrossGames) {
        return 1;
    }

    int firstMiddlePaircrossGames = entry1->results->middlePairCrossGamesWon +
            entry1->results->middlePairCrossGamesLost;
    int secondMiddlePaircrossGames = entry2->results->middlePairCrossGamesWon +
            entry2->results->middlePairCrossGamesLost;
    if (firstMiddlePaircrossGames > secondMiddlePaircrossGames) {
        return - 1;
    } else if (firstMiddlePaircrossGames < secondMiddlePaircrossGames) {
        return 1;
    }

    int firstLowerPaircrossGames = entry1->results->middlePairCrossGamesWon +
            entry1->results->middlePairCrossGamesLost;
    int secondLowerPaircrossGames = entry2->results->middlePairCrossGamesWon +
            entry2->results->middlePairCrossGamesLost;
    if (firstLowerPaircrossGames > secondLowerPaircrossGames) {
        return - 1;
    } else if (firstLowerPaircrossGames < secondLowerPaircrossGames) {
        return 1;
    }
    
    return -1;
}

Array* getOrderedPlayers(Context* context, int teamID) {
    Array* games = findGamesByTeamID(context, teamID);
    int numberOfGames = array_size(games);
    Array* results = array_create();
    time_t currentTime = time(NULL);
    for (int i_game = 0; i_game < numberOfGames; ++i_game) {
        Game* game = array_get(games, i_game);
        if (currentTime < game->dateTime) {
            continue;
        }
        calculatePlayerGameResults(context, results, game, teamID);
    }

    int numberOfPlayers = array_size(results);
    PlayerWithResults* copy[numberOfPlayers];
    for (int i_entry = 0; i_entry < numberOfPlayers; ++i_entry) {
        copy[i_entry] = array_get(results, i_entry);
    }
    array_delete(results);

    qsort(copy, numberOfPlayers, sizeof(PlayerWithResults*), compareEntries);

    results = array_create();
    for (int i_entry = 0; i_entry < numberOfPlayers; ++i_entry) {
        array_add(results, copy[i_entry]);
    }

    return results;
}

static void calculatePlayerGameResults(Context* context, Array* result, Game* game, const int teamID) {
    bool isHomeTeam = (teamID == game->homeTeamID);
    int numberOfPlayers = array_size(game->homePlayerIDs);
    for (int i_player = 0; i_player < numberOfPlayers; ++i_player) {
        int playerID;
        if (isHomeTeam) {
            playerID = *(int*) array_get(game->homePlayerIDs, i_player);
        } else {
            playerID = *(int*) array_get(game->guestPlayerIDs, i_player);
        }
        addPlayerEntry(context, result, playerID);
    }
    calculatePairCrossResults(context, result, game, isHomeTeam, UPPER);
    calculatePairCrossResults(context, result, game, isHomeTeam, MIDDLE);
    calculatePairCrossResults(context, result, game, isHomeTeam, LOWER);
}

static void calculatePairCrossResults(Context* context, Array* results, Game* game, 
        bool isHomeTeam, PairCross pairCross) {
    int matchIndexes[3][4] = {{3, 4, 9, 10},
                              {5, 6, 11, 12},
                              {7, 8, 13, 14}};

    for (int i_match = 0; i_match < 4; ++i_match) {
        int matchIndex = matchIndexes[pairCross][i_match];
        int matchID = *(int*) array_get(game->matchIDs, matchIndex);
        Match* match = findMatchByID(context, matchID);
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
        PlayerWithResults* entry;
        if (isHomeTeam) {
            entry = findPlayerEntry(results, match->home.playerId);
        } else {
            entry = findPlayerEntry(results, match->guest.playerId);
        }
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
    PlayerWithResults* entity = malloc(sizeof(PlayerWithResults));
    entity->player = findPlayerByID(context, playerID);
    entity->results = calloc(1, sizeof(PlayerResults));
    array_add(results, entity);
}

static bool isPlayerInResults(Array* results, const int playerID) {
    int numberOfEntries = array_size(results);
    for (int i_entry = 0; i_entry < numberOfEntries; ++i_entry) {
        PlayerWithResults* entry = array_get(results, i_entry);
        if (playerID == entry->player->id) {
            return true;
        }
    }
    return false;
}

static PlayerWithResults* findPlayerEntry(Array* results, int playerID) {
    int numberOfEntries = array_size(results);
    for (int i_entry = 0; i_entry < numberOfEntries; ++i_entry) {
        PlayerWithResults* entry = array_get(results, i_entry);
        if (playerID == entry->player->id) {
            return entry;
        }
    }
    return NULL;
}

void validateScreenSelection(Context* context) {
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
