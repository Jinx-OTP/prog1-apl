#include <stdio.h>
#include <stdlib.h>

#include "representation-logic.h"
#include "../screen-utils.h"
#include "../../data-access/data-access.h"
#include "../../models/array.h"
#include "../../models/context.h"
#include "../../models/game.h"

static int compareByDate(const void* first, const void* second) {
    const GameMatch* match1 = *(const GameMatch**) first;
    const GameMatch* match2 = *(const GameMatch**) second;
    if (match1->game->dateTime < match2->game->dateTime) {
        return 1;
    }
    return -1;
}

Array* getOrderedMatches(Context* context, MatchType type) {
    int playerID = context->screenSelection->id;
    Array* matches = (SINGLE == type)
            ? findSingleMatchesByPlayerID(context, playerID)
            : findDoubleMatchesByPlayerID(context, playerID);
    int numberOfMatches = array_size(matches);
    Array* gameMatches = array_create();
    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        Match* match = array_get(matches, i_match);
        Game* game = findGameOfMatch(context, match);
        GameMatch* gameMatch = malloc(sizeof(GameMatch));
        gameMatch->game = game;
        gameMatch->match = match;
        array_add(gameMatches, gameMatch);
    }
    array_delete(matches);

    array_sort(gameMatches, sizeof(GameMatch*), compareByDate);

    return gameMatches;
}

void validatePlayerScreenSelection(Context* context) {
    if (PLAYER != context->screenSelection->entityType) {
        printf("Invalid Entity type passed to Player screen: %d\n", 
                context->screenSelection->entityType);
        exit(EXIT_FAILURE);
    }

    int playerID = context->screenSelection->id;
    Player* player = findPlayerByID(context, playerID);
    if (NULL == player) {
        printf("Invalid player ID passed! Id: %d does not exist.\n", playerID);
        exit(EXIT_FAILURE);
    }
}
