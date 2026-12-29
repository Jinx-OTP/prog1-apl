#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "main-screen-logic.h"
#include "../../debug.h"
#include "../../data-access/data-access.h"
#include "../../models/array.h"
#include "../../models/game.h"
#include "../../models/match.h"

static void calculateGameResult(Context* context, TeamResults* result, Game* game, bool isHomeTeam);
static void calculateMatchResult(Context* context, TeamResults* result, Match* match, bool isHomeTeam);
static void printTeamResults(TeamResults* results);
static bool startsWith(char* start, char* string);

static TeamResults* calculateTeamResults(Context* context, Team* team) {
    TeamResults* result = calloc(1, sizeof(TeamResults));
    Array* games = findGamesByTeamID(context, team->id);
    int numberOfGames = array_size(games);
    time_t currentTime = time(NULL);
    for (int i_game = 0; i_game < numberOfGames; ++i_game) {
        Game* game = array_get(games, i_game);
        if (currentTime < game->dateTime) {
            continue;
        }
        bool isHomeTeam = (game->homeTeamID == team->id);
        calculateGameResult(context, result, game, isHomeTeam);
    }
    return result;
}

static void calculateGameResult(Context* context, TeamResults* result, Game* game, bool isHomeTeam) {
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

static void calculateMatchResult(Context* context, TeamResults* result, Match* match, bool isHomeTeam) {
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

static int compareTeamsWithResults(const void* first, const void* second) {
    const TeamWithResults* team1 = *(const TeamWithResults**) first;
    const TeamWithResults* team2 = *(const TeamWithResults**) second;

    int gameDifferenceTeam1 = team1->results->gamesWon - team1->results->gamesLost;
    int gameDifferenceTeam2 = team2->results->gamesWon - team2->results->gamesLost;
    if (gameDifferenceTeam1 > gameDifferenceTeam2) {
        return -1;
    } else if (gameDifferenceTeam1 < gameDifferenceTeam2) {
        return 1;
    }

    int matchDifferenceTeam1 = team1->results->matchesWon - team1->results->matchesLost;
    int matchDifferenceTeam2 = team2->results->matchesWon - team2->results->matchesLost;
    if (matchDifferenceTeam1 > matchDifferenceTeam2) {
        return -1;
    } else if (matchDifferenceTeam1 < matchDifferenceTeam2) {
        return 1;
    }

    int setDifferenceTeam1 = team1->results->matchesWon - team1->results->matchesLost;
    int setDifferenceTeam2 = team2->results->matchesWon - team2->results->matchesLost;
    if (setDifferenceTeam1 > setDifferenceTeam2) {
        return -1;
    } else if (setDifferenceTeam1 < setDifferenceTeam2) {
        return 1;
    }

    int pointDifferenceTeam1 = team1->results->matchesWon - team1->results->matchesLost;
    int pointDifferenceTeam2 = team2->results->matchesWon - team2->results->matchesLost;
    if (pointDifferenceTeam1 > pointDifferenceTeam2) {
        return -1;
    } else if (pointDifferenceTeam1 < pointDifferenceTeam2) {
        return 1;
    }

    return -1;
}

struct Array* getOrderedTeams(Context* context) {

    int numberOfTeams = array_size(context->data->teams);
    TeamWithResults* orderedTeams[numberOfTeams];

    // initialization of array 
    for (int i_team = 0; i_team < numberOfTeams; ++i_team) {
        Team* team = array_get(context->data->teams, i_team);
        TeamResults* results = calculateTeamResults(context, team);
        TeamWithResults* teamWithResult = malloc(sizeof(TeamWithResults));
        teamWithResult->team = team;
        teamWithResult->results = results;
        orderedTeams[i_team] = teamWithResult;
    }

    qsort(orderedTeams, numberOfTeams, sizeof(TeamWithResults*), compareTeamsWithResults);

    Array* result = array_create();
    for (int i_team = 0; i_team < numberOfTeams; ++i_team) {
        array_add(result, orderedTeams[i_team]);
    }
    return result;
}

void handleUserInput(Context* context) {
    char inputBuffer[128];
    bool isValidInput = false;
    do {
        fgets(inputBuffer, 128, stdin);

        if (startsWith("exit", inputBuffer)) {
            // TODO: save all data
            exit(EXIT_SUCCESS);
        } else if (startsWith("view", inputBuffer)) {
            char idString[128];
            for (int i_string = 5; i_string < 128; ++i_string) {
                if ('\0' == inputBuffer[i_string]) {
                    idString[i_string - 5] = '\0';
                    break;
                }
                idString[i_string - 5] = inputBuffer[i_string];
            }

            DEBUG_PRINT("Copied string: %s\n", idString);

            int teamID = atoi(idString);
            Team* team = findTeamByID(context, teamID);
            if (NULL == team) {
                continue;
            }

            context->screenSelection->entityType = TEAM;
            context->screenSelection->id = teamID;
            context->screenType = TEAM_SCREEN;
            isValidInput = true;
        }
    } while (!isValidInput);
}

static bool startsWith(char* start, char* string) {
    return (0 == strncmp(start, string, strlen(start)));
}
