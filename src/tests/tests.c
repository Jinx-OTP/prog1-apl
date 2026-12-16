#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tests.h"
#include "../models/player.h"
#include "../models/game.h"

static Player* initializeTestPlayer() {
    Player* player = malloc(sizeof(Player));

    player->id = 3;

    player->firstName = malloc(20);
    strcpy(player->firstName, "Gunter");

    player->lastName = malloc(20);
    strcpy(player->lastName, "Herbert");

    player->games = array_create(sizeof(Game));
    int* gameID = malloc(sizeof(int));
    *gameID = 3;
    array_add(player->games, gameID);
    gameID = malloc(sizeof(int));
    *gameID = 4;
    array_add(player->games, gameID);
    gameID = malloc(sizeof(int));
    *gameID = 8;
    array_add(player->games, gameID);

    return player;
}

static void freePlayer(Player* player) {
    free(player->firstName);
    free(player->lastName);

    int gamesSize = array_size(player->games);
    for (int index = 0; index < gamesSize; ++index) {
        int* item = array_get(player->games, index);
        free(item);
    }
    array_delete(player->games);

    free(player);
}

static void testPrintPlayer() {
    Player* player = initializeTestPlayer();
    printPlayer(player);
    freePlayer(player);
}

static void testPrintEntities() {
    testPrintPlayer();
}

void runAllTests() {
    testPrintEntities();
}
