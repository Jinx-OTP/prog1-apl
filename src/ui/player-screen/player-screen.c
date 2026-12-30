#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "player-screen.h"
#include "../screen-utils.h"
#include "../../data-access/data-access.h"
#include "../../models/player.h"
#include "../../models/context.h"
#include "../../models/entity-types.h"

static void validateScreenSelection(Context* context);
static void printPlayerHeader(Context* context);
static void printSingleMatchHistory(Context* context);
static void printDoubleMatchHistory(Context* context);
static void printOptions();
static void handleInput(Context* context);
static bool switchToMainView(Context* context);
static bool switchToGameView(Context* context, char* input);
static bool handleEdit(Context* context);

static const int SEPERATOR_SIZE = 99;

typedef struct GameMatch {
    Game* game;
    Match* match;
} GameMatch;

void runPlayerScreen(Context* context) {
    validateScreenSelection(context);
    printPlayerHeader(context);
    printSingleMatchHistory(context);
    printDoubleMatchHistory(context);
    printOptions();
    handleInput(context);
}

static void validateScreenSelection(Context* context) {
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

static void printPlayerHeader(Context* context) {
    int playerID = context->screenSelection->id;
    Player* player = findPlayerByID(context, playerID);

    printHorizontalSeperator(SEPERATOR_SIZE);
    printf("| %3d | %12s %-12s %63s |\n", player->id, player->firstName, player->lastName, "");
    printHorizontalSeperator(SEPERATOR_SIZE);
}

static int compareByDate(const void* first, const void* second) {
    const GameMatch* match1 = *(const GameMatch**) first;
    const GameMatch* match2 = *(const GameMatch**) second;
    if (match1->game->dateTime < match2->game->dateTime) {
        return 1;
    }
    return -1;
}

static void printSingleMatchHistory(Context* context) {
    int playerID = context->screenSelection->id;
    Array* matches = findSingleMatchesByPlayerID(context, playerID);
    int numberOfMatches = array_size(matches);
    GameMatch* gameMatches[numberOfMatches];
    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        Match* match = array_get(matches, i_match);
        Game* game = findGameOfMatch(context, match);
        GameMatch* gameMatch = malloc(sizeof(GameMatch));
        gameMatch->game = game;
        gameMatch->match = match;
        gameMatches[i_match] = gameMatch;
    }
    array_delete(matches);

    qsort(gameMatches, numberOfMatches, sizeof(GameMatch*), compareByDate);

    printf("\n");
    printHorizontalSeperator(SEPERATOR_SIZE);
    printf("| ID  | %-23s | %-23s | %-29s | %-5s |\n", "Date", "Name", "Points", "Sets");
    printHorizontalSeperator(SEPERATOR_SIZE);

    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        GameMatch* gameMatch = gameMatches[i_match];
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
}

static void printDoubleMatchHistory(Context* context) {
    int playerID = context->screenSelection->id;
    Array* matches = findDoubleMatchesByPlayerID(context, playerID);
    int numberOfMatches = array_size(matches);
    GameMatch* gameMatches[numberOfMatches];
    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        Match* match = array_get(matches, i_match);
        Game* game = findGameOfMatch(context, match);
        GameMatch* gameMatch = malloc(sizeof(GameMatch));
        gameMatch->game = game;
        gameMatch->match = match;
        gameMatches[i_match] = gameMatch;
    }
    array_delete(matches);

    qsort(gameMatches, numberOfMatches, sizeof(GameMatch*), compareByDate);

    printf("\n");
    printHorizontalSeperator(SEPERATOR_SIZE);
    printf("| ID  | %-23s | %-23s | %-29s | %-5s |\n", "Date/Partner", "Opponent", "Points", "Sets");
    printHorizontalSeperator(SEPERATOR_SIZE);

    for (int i_match = 0; i_match < numberOfMatches; ++i_match) {
        GameMatch* gameMatch = gameMatches[i_match];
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

static void handleInput(Context* context) {
    char input[128];
    bool isValidInput = false;
    do {
        fgets(input, 128, stdin);
        if (startsWith("back", input)) {
            isValidInput = switchToMainView(context);
        } else if (startsWith("view", input)) {
            isValidInput = switchToGameView(context, input);
        } else if (startsWith("edit", input)) {
            isValidInput = handleEdit(context);
        }
    } while (!isValidInput);
}

static bool switchToMainView(Context* context) {
    context->screenSelection->entityType = 0;
    context->screenSelection->id = 0;
    context->screenType = MAIN_SCREEN;
    return true;
}

static bool switchToGameView(Context* context, char* input) {
    for (int i_input = 5; i_input < strlen(input); ++i_input) {
        input[i_input - 5] = input[i_input];
    }
    int matchID = atoi(input);
    Match* match = findMatchByID(context, matchID);
    if (NULL == match) {
        printf("Match with id %d does not exist!\n", matchID);
        return false;
    }
    Game* game = findGameOfMatch(context, match);
    context->screenSelection->entityType = GAME;
    context->screenSelection->id = game->id;
    context->screenType = GAME_SCREEN;
    return true;
}

static bool handleEdit(Context* context) {
    Player* player = findPlayerByID(context, context->screenSelection->id);
    char input[128];

    printf("Enter new first name or nothing to keep (%s): ", player->firstName);
    fgets(input, 128, stdin);
    if ('\n' != input[0]) {
        int lastIndex = strlen(input) - 1;
        input[lastIndex] = '\0';
        char* newName = malloc(strlen(input));
        strcpy(newName, input);
        free(player->firstName);
        player->firstName = newName;
    }

    printf("Enter new last name or nothing to keep (%s): ", player->lastName);
    fgets(input, 128, stdin);
    if ('\n' != input[0]) {
        int lastIndex = strlen(input) - 1;
        input[lastIndex] = '\0';
        char* newName = malloc(strlen(input));
        strcpy(newName, input);
        free(player->lastName);
        player->lastName = newName;
    }

    return true;
}
