#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "team-screen.h"
#include "../screen-utils.h"
#include "../../debug.h"
#include "../../data-access/data-access.h"
#include "../../models/entity-types.h"
#include "../../models/player.h"
#include "../../models/screen-types.h"

static bool handleEdit(Context* context);
static bool switchToMainView(Context* context);
static bool switchView(Context* context, char* input);
static bool switchToPlayerView(Context* context, char* copy);
static bool switchToGameView(Context* context, char* input);

void handleInputTeamScreen(Context* context) {
    char input[128];
    bool isValidInput = false;
    do {
        fgets(input, 128, stdin);
        if (startsWith("back", input)) {
            isValidInput = switchToMainView(context);
        } else if (startsWith("view", input)) {
            isValidInput = switchView(context, input);
        } else if (startsWith("edit", input)) {
            isValidInput = handleEdit(context); 
        }
    } while (!isValidInput);
}

static bool handleEdit(Context* context) {
    Team* team = findTeamByID(context, context->screenSelection->id);
    char input[128];

    printf("Enter new team name or nothing to keep the current name (%s): ", team->name);
    fgets(input, 128, stdin);
    if ('\n' != input[0]) {
        int lastIndex = strlen(input) - 1;
        input[lastIndex] = '\0';
        char* newName = malloc(strlen(input));
        strcpy(newName, input);
        free(team->name);
        team->name = newName;
    }
    return true;
}

static bool switchToMainView(Context* context) {
    context->screenSelection->entityType = 0;
    context->screenSelection->id = 0;
    context->screenType = MAIN_SCREEN;
    return true;
}

static bool switchView(Context* context, char* input) {
    char copy[128];
    for (int i_input = 5; i_input < strlen(input); ++i_input) {
        copy[i_input - 5] = input[i_input];
    }
    if (startsWith("game", copy)) {
        return switchToGameView(context, copy);
    } else if (startsWith("player", copy)) {
        return switchToPlayerView(context, copy);
    }
}

static bool switchToPlayerView(Context* context, char* copy) {
    for (int i_copy = 7; i_copy < strlen(copy); ++i_copy) {
        copy[i_copy - 7] = copy[i_copy];
    }
    int playerID = atoi(copy);
    Player* player = findPlayerByID(context, playerID);
    if (NULL == player) {
        printf("Invalid player id: %d\n", playerID);
        return false;
    }
    context->screenSelection->entityType = PLAYER;
    context->screenSelection->id = playerID;
    context->screenType = PLAYER_SCREEN;
    return true;
}

static bool switchToGameView(Context* context, char* input) {
    for (int i_copy = 5; i_copy < strlen(input); ++i_copy) {
        input[i_copy - 5] = input[i_copy];
    }
    int gameID = atoi(input);
    Game* game = findGameByID(context, gameID);
    if (NULL == game) {
        printf("Invalid Game id: %d\n", gameID);
        return false;
    }
    context->screenSelection->entityType = GAME;
    context->screenSelection->id = gameID;
    context->screenType = GAME_SCREEN;
    return true;    
}

