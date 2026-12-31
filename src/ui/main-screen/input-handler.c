#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "representation-logic.h"
#include "../screen-utils.h"
#include "../../debug.h"
#include "../../data-access/data-access.h"
#include "../../models/game.h"

static bool switchToTeamView(Context* context, char* input);
static void saveAndExit(Context* context);

void handleInputMainScreen(Context* context) {
    char input[128];
    bool isValidInput = false;
    do {
        fgets(input, 128, stdin);

        if (startsWith("exit", input)) {
            saveAndExit(context);
        } else if (startsWith("view", input)) {
            isValidInput = switchToTeamView;
        }
    } while (!isValidInput);
}

static bool switchToTeamView(Context* context, char* input) {
    char idString[128];
    for (int i_string = 5; i_string < 128; ++i_string) {
        if ('\0' == input[i_string]) {
            idString[i_string - 5] = '\0';
            break;
        }
        idString[i_string - 5] = input[i_string];
    }

    DEBUG_PRINT("Copied string: %s\n", idString);

    int teamID = atoi(idString);
    Team* team = findTeamByID(context, teamID);
    if (NULL == team) {
        printf("Team with id %d not found!\n", teamID);
        return false;
    }

    context->screenSelection->entityType = TEAM;
    context->screenSelection->id = teamID;
    context->screenType = TEAM_SCREEN;
    return true;

}

static void saveAndExit(Context* context) {
    // TODO: save all data
    exit(EXIT_SUCCESS);
}
