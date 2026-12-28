#include <stdio.h>
#include <stdlib.h>

#include "main-screen.h"
#include "../debug.h"
#include "../models/array.h"
#include "../models/context.h"
#include "../models/team.h"

static void printTeams(Context* context);

void runMainScreen(Context* context) {

    printTeams(context);
    printf("Main Screen works!\n");
    exit(0);
}

static void printHorizontalSeperator() {
    printf("------------------------------------------------------------\
----------------------------------------\n");
}

static void printTeams(Context* context) {
    DEBUG_PRINT("Called funktion printTeams(Context*).\n");
    Array* teams = context->data->teams;
    int amountTeams = array_size(teams);
    for (int i_team = 0; i_team < amountTeams; ++i_team) {
        printHorizontalSeperator();
        Team* team = (Team*) array_get(teams, i_team);
        printf("| %3d | %-20s |\n", team->id, team->name);
    }
    printHorizontalSeperator();

}
