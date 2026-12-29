#include <stdio.h>

#include "player.h"
#include "array.h"

void printPlayer(Player* player) {
    if (NULL == player) {
        printf("Player: NULL");
        return;
    }
    printf("Player: {id: %d, firstName: %s, lastName: %s\n",
        player->id, player->firstName, player->lastName);
}
