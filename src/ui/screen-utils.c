#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "screen-utils.h"
#include "../data-access/data-access.h"
#include "../models/context.h"
#include "../models/game.h"
#include "../models/match.h"

void calculateGameResult(Context* context, TeamResults* result, Game* game, bool isHomeTeam) {
    Array* matches = findMatchesOfGame(context, game);
    int numberOfMatches = array_size(matches);
    int gameMatchesWon = result->matchesWon;
    int gameMatchesLost = result->matchesLost;
    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        Match* match = array_get(matches, i_match);
        calculateMatchResult(context, result, match, isHomeTeam);
    }
    gameMatchesWon = result->matchesWon - gameMatchesWon;
    gameMatchesLost = result->matchesLost - gameMatchesLost;
    (gameMatchesWon > gameMatchesLost) ? ++result->gamesWon : ++result->gamesLost;
}

void calculateMatchResult(Context* context, TeamResults* result, Match* match, bool isHomeTeam) {
    int homeSets = 0;
    int homePoints = 0;
    int guestSets = 0;
    int guestPoints = 0;

    int numberOfSets = array_size(match->sets);
    for (int i_set = 0; i_set < numberOfSets; ++i_set) {
        MatchSet* set = array_get(match->sets, i_set);
        if (isHomeTeam) {
            homePoints += set->homePoints;
            guestPoints += set->guestPoints;
            (set->homePoints > set->guestPoints) ? ++homeSets : ++guestSets;
        } else {
            homePoints += set->guestPoints;
            guestPoints += set->homePoints;
            (set->homePoints < set->guestPoints) ? ++homeSets : ++guestSets;
        }
    }

    result->pointsWon += homePoints;
    result->setsWon += homeSets;
    result->pointsLost += guestPoints;
    result->setsLost += guestSets;
    (homeSets > guestSets) ? ++result->matchesWon : ++result->matchesLost;
}

bool startsWith(char* start, char* string) {
    return (0 == strncmp(start, string, strlen(start)));
}

void printHorizontalSeperator(int size) {
    for (int i = 0; i < size; ++i) {
        printf("-");
    }
    printf("\n");
}
