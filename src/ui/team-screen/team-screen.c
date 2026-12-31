#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "team-screen.h"
#include "input-handler.h"
#include "representation-logic.h"
#include "../screen-utils.h"
#include "../../debug.h"
#include "../../data-access/data-access.h"
#include "../../models/array.h"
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

static void printTeamHeader(Context* context, int teamID);
static void printPlayers(Context* context, int teamID);
static void printGames(Context* context, int teamID);
static void printOptions();

static const int SEPERATOR_SIZE = 89;

void runTeamScreen(Context* context) {
    validateScreenSelection(context);

    int teamID = context->screenSelection->id;
    printTeamHeader(context, teamID);
    printPlayers(context, teamID);
    printGames(context, teamID);
    printOptions();
    handleInputTeamScreen(context);
}

static void printOptions() {
    printf("\nEdit Team: edit\n");
    printf("View Player: view player <player id>\n");
    printf("View Game: view game <game id>\n");
    printf("Back to Main Screen: back\n");
}

static void printTeamHeader(Context* context, int teamID) {
    Team* team = findTeamByID(context, teamID);

    printHorizontalSeperator(SEPERATOR_SIZE);
    printf("| %3d | %-79s |\n", team->id, team->name);
    printHorizontalSeperator(SEPERATOR_SIZE);

}

static void printPlayers(Context* context, int teamID) {
    Array* orderedPlayers = getOrderedPlayers(context, teamID);
    int numberOfPlayers = array_size(orderedPlayers);
    printf("\n");
    printHorizontalSeperator(SEPERATOR_SIZE);
    printf("| %-3s | %-23s | %-11s | %-11s | %-11s | %-11s |\n", "ID", "Name", "Upper PC", 
            "Middle PC", "Lower PC", "Total");
    printHorizontalSeperator(SEPERATOR_SIZE);
    for (int i_player = 0; i_player < numberOfPlayers; ++i_player) {
        struct PlayerWithResults* entry = array_get(orderedPlayers, i_player);
        Player* player = entry->player;
        struct PlayerResults* results = entry->results;

        printf("| %3d | %11s %-11s | %5d:%-5d | %5d:%-5d | %5d:%-5d | %5d:%-5d |\n", 
                player->id, 
                player->firstName, 
                player->lastName, 
                results->upperPairCrossGamesWon, 
                results->upperPairCrossGamesLost,
                results->middlePairCrossGamesWon,
                results->middlePairCrossGamesLost,
                results->lowerPairCrossGamesWon,
                results->lowerPairCrossGamesLost,
                results->totalGamesWon,
                results->totalGamesLost);
        printHorizontalSeperator(SEPERATOR_SIZE);
        free(results);
        free(entry);
    }
    array_delete(orderedPlayers);
}

static void printGames(Context* context, int teamID) {
    Array* orderedGames = getOrderedGames(context, teamID);
    int numberOfGames = array_size(orderedGames);

    printf("\n");
    printHorizontalSeperator(SEPERATOR_SIZE);
    printf("| ID  | %-17s | %-22s | %-22s | %-9s |\n", "Date", "Home Team", "Guest Team", "Result");
    printHorizontalSeperator(SEPERATOR_SIZE);

    for (int i_game = 0; i_game < numberOfGames; ++i_game) {
        Game* game = array_get(orderedGames, i_game);
        TeamResults results = {0, 0, 0, 0, 0, 0, 0, 0};
        calculateGameResult(context, &results, game, false);
        Team* homeTeam = findTeamByID(context, game->homeTeamID);
        Team* guestTeam = findTeamByID(context, game->guestTeamID);
        char dateString[17];
        strftime(dateString, 17, "%Y-%m-%d %H:%M", localtime(&game->dateTime));

        printf("| %3d | %17s | %-22s | %-22s | %4d:%-4d |\n",
                game->id,
                dateString,
                homeTeam->name,
                guestTeam->name,
                results.matchesWon,
                results.matchesLost);
        printHorizontalSeperator(SEPERATOR_SIZE);
    }
    array_delete(orderedGames);
}
