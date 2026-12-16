#include <stdio.h>

#include "player.h"
#include "array.h"

void printPlayer(Player* player) {
    if (NULL == player) {
        printf("Player: NULL");
        return;
    }
    printf("Player: {id: %d, firstName: %s, lastName: %s",
        player->id, player->firstName, player->lastName);
    Array* games = player->games;
    int gamesSize = array_size(games);
    if (0 >= gamesSize) {
        printf(", games: []}\n");
        return;
    }
    printf("games: [%d", *(int*)(array_get(games, 0)));
    for (int index = 1; index < gamesSize; ++index) {
        printf(", %d", *(int*)(array_get(games, index)));
    }
    printf("]}\n");
}
