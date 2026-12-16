#ifndef PLAYER_HEADER
#define PLAYER_HEADER

#include "array.h"

typedef struct Player {
    int id;
    char* firstName;
    char* lastName;
    Array* games;
} Player;

void printPlayer(Player* player);

#endif
