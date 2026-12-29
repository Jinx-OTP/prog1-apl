#include <stdio.h>
#include <stdlib.h>

#include "main-screen.h"
#include "main-screen-logic.h"
#include "../../models/array.h"
#include "../../models/context.h"
#include "../../models/team.h"

static void printTeams(Context* context);
static void printHorizontalSeperator();
static void printTableHeader();
static void printInputOptions();

void runMainScreen(Context* context) {
    printTeams(context);
    printInputOptions();
    handleUserInput(context);
}

static void printTeams(Context* context) {
    printHorizontalSeperator();
    printTableHeader();

    Array* orderedTeams = getOrderedTeams(context);
    int amountTeams = array_size(orderedTeams);
    for (int i_team = 0; i_team < amountTeams; ++i_team) {
        TeamWithResults* teamWithResults = array_get(orderedTeams, i_team);
        Team* team = teamWithResults->team;
        TeamResults* results = teamWithResults->results;
        printHorizontalSeperator();
        printf("| %7d | %-20s | %5d:%-5d | %3d:%-3d | %3d:%-3d | %3d:%-3d |\n", team->id, team->name,
            results->pointsWon, results->pointsLost, results->setsWon, results->setsLost,
            results->matchesWon, results->matchesLost, results->gamesWon, results->gamesLost);
        free(results);
    }

    array_delete(orderedTeams);
    printHorizontalSeperator();
}

static void printHorizontalSeperator() {
    printf("------------------------------------------------------------------------------\n");
}

static void printTableHeader() {
    printf("| %-7s | %-20s | %-11s | %-7s | %-7s | %-7s |\n", "Team ID", "Team Name", "Points", 
            "Matches", "Sets", "Games");
}

static void printTeamResults(struct TeamResults* results) {
    printf("TeamResults{gamesWon: %d, gamesLost: %d, matchesWon: %d, matchesLost: %d, setsWon: %d, \
setsLost: %d, pointsWon: %d, pointsLost: %d}\n", results->gamesWon, results->gamesLost, 
        results->matchesWon, results->matchesLost, results->setsWon, results->setsLost, 
        results->pointsWon, results->pointsLost);
}

static void printInputOptions() {
    printf("Options:\n");
    printf("View Team: view <team id>\n");
    printf("Exit: exit\n");
}
