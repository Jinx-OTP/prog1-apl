#ifndef GAME_HEADER
#define GAME_HEADER

#include <time.h>

#include "array.h"

typedef struct Game {
    int id;
    char* location;
    time_t dateTime;
    Array* homePlayers;
    Array* guestPlayers;
    Array* matches;
} Game;

void printGame(Game* game);

#endif
