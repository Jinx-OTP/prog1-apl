#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "player-screen.h"
#include "input-handler.h"
#include "representation-logic.h"
#include "../screen-utils.h"
#include "../../data-access/data-access.h"
#include "../../models/array.h"
#include "../../models/player.h"
#include "../../models/context.h"

static void printPlayerHeader(Context* context);
static void printSingleMatchHistory(Context* context);
static void printDoubleMatchHistory(Context* context);
static void printOptions();

static const int SEPERATOR_SIZE = 99;


void runPlayerScreen(Context* context) {
    validatePlayerScreenSelection(context);
    printPlayerHeader(context);
    printSingleMatchHistory(context);
    printDoubleMatchHistory(context);
    printOptions();
    handleInputPlayerScreen(context);
}

static void printPlayerHeader(Context* context) {
    int playerID = context->screenSelection->id;
    Player* player = findPlayerByID(context, playerID);

    printHorizontalSeperator(SEPERATOR_SIZE);
    printf("| %3d | %12s %-12s %63s |\n", player->id, player->firstName, player->lastName, "");
    printHorizontalSeperator(SEPERATOR_SIZE);
}


static void printSingleMatchHistory(Context* context) {
    int playerID = context->screenSelection->id;
    Array* gameMatches = getOrderedMatches(context, SINGLE);
    int numberOfMatches = array_size(gameMatches);

    printf("\n");
    printHorizontalSeperator(SEPERATOR_SIZE);
    printf("| ID  | %-23s | %-23s | %-29s | %-5s |\n", "Date", "Name", "Points", "Sets");
    printHorizontalSeperator(SEPERATOR_SIZE);

    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        GameMatch* gameMatch = array_get(gameMatches, i_match);
        Game* game = gameMatch->game;
        Match* match = gameMatch->match;

        char dateString[17];
        strftime(dateString, 17, "%Y-%m-%d %H:%M", localtime(&game->dateTime));

        bool isHomeTeam = (playerID == match->home.playerId);

        Player* opponentPlayer = (isHomeTeam)
                ? findPlayerByID(context, match->guest.playerId)
                : findPlayerByID(context, match->home.playerId);

        TeamResults matchResult = {0, 0, 0, 0, 0, 0, 0, 0};
        calculateMatchResult(context, &matchResult, match, isHomeTeam);

        printf("| %3d | %-23s | %11s %-11s | ", match->id, dateString, opponentPlayer->firstName, 
                opponentPlayer->lastName);

        int numberOfSets = array_size(match->sets);
        for (int i_set = 0; i_set < numberOfSets; ++i_set) {
            MatchSet* set = array_get(match->sets, i_set);
            if (isHomeTeam) {
                printf("%2d:%-2d ", set->homePoints, set->guestPoints);
            } else {
                printf("%2d:%-2d ", set->guestPoints, set->homePoints);
            }
        }
        for (int i_set = numberOfSets; i_set < 5; ++i_set) {
            printf("      ");
        }
        printf("| %2d:%-2d |\n", matchResult.setsWon, matchResult.setsLost);
        printHorizontalSeperator(SEPERATOR_SIZE);
        free(gameMatch);
    }
    array_delete(gameMatches);
}

static void printDoubleMatchHistory(Context* context) {
    int playerID = context->screenSelection->id;
    Array* gameMatches = getOrderedMatches(context, DOUBLE);
    int numberOfMatches = array_size(gameMatches);

    printf("\n");
    printHorizontalSeperator(SEPERATOR_SIZE);
    printf("| ID  | %-23s | %-23s | %-29s | %-5s |\n", "Date/Partner", "Opponent", "Points", "Sets");
    printHorizontalSeperator(SEPERATOR_SIZE);

    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        GameMatch* gameMatch = array_get(gameMatches, i_match);
        Game* game = gameMatch->game;
        Match* match = gameMatch->match;

        DoublePlayers* home = match->home.doublePlayers;
        DoublePlayers* guest = match->guest.doublePlayers;
        bool isHomeTeam = (playerID == home->playerOneID || playerID == home->playerTwoID);
        
        char dateString[17];
        strftime(dateString, 17, "%Y-%m-%d %H:%M", localtime(&game->dateTime));

        int opponentOneID = (isHomeTeam) ? guest->playerOneID : home->playerOneID;
        int opponentTwoID = (isHomeTeam) ? guest->playerTwoID : home->playerTwoID;
        int partnerID = (isHomeTeam) 
                ? ((playerID == home->playerOneID) ? home->playerTwoID : home->playerOneID)
                : ((playerID == guest->playerOneID) ? guest->playerTwoID : guest->playerOneID);
        Player* opponentOne = findPlayerByID(context, opponentOneID);
        Player* opponentTwo = findPlayerByID(context, opponentTwoID);
        Player* partner = findPlayerByID(context, partnerID);

        TeamResults matchResult = {0, 0, 0, 0, 0, 0, 0, 0};
        calculateMatchResult(context, &matchResult, match, isHomeTeam);

        printf("| %3d | %-23s | %11s %-11s | ", 
                match->id,
                dateString,
                opponentOne->firstName, opponentOne->lastName);
        
        int numberOfSets = array_size(match->sets);
        for (int i_set = 0; i_set < numberOfSets; ++i_set) {
            MatchSet* set = array_get(match->sets, i_set);
            (isHomeTeam) 
                    ? printf("%2d:%-2d ", set->homePoints, set->guestPoints)
                    : printf("%2d:%-2d ", set->guestPoints, set->homePoints);
        }
        for (int i_set = numberOfSets; i_set < 5; ++i_set) {
            printf("      ");
        }
        printf("| %2d:%-2d |\n", matchResult.setsWon, matchResult.setsLost);

        printf("| %3s | %11s %-11s | %11s %-11s | %29s | %5s |\n", 
                "", 
                partner->firstName, partner->lastName,
                opponentTwo->firstName, opponentTwo->lastName,
                "", "");
        printHorizontalSeperator(SEPERATOR_SIZE);
        free(gameMatch);
    }
}

static void printOptions() {
    printf("Edit: edit\n");
    printf("View Game of Match: view <match id>\n");
    printf("Back to Main screen: back\n");
}

