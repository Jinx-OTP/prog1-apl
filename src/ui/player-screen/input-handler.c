#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "input-handler.h"
#include "../screen-utils.h"
#include "../../data-access/data-access.h"
#include "../../models/player.h"
#include "../../models/context.h"
#include "../../models/entity-types.h"

static bool switchToMainView(Context* context);
static bool switchToGameView(Context* context, char* input);
static bool handleEdit(Context* context);

void handleInputPlayerScreen(Context* context) {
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
