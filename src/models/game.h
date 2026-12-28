#ifndef GAME_HEADER
#define GAME_HEADER

#include <time.h>

#include "array.h"

typedef struct Game {
    int id;
    char* location;
    time_t dateTime;
    int homeTeamID;
    int guestTeamID;
    Array* homePlayerIDs;
    Array* guestPlayerIDs;
    Array* matchIDs;
} Game;

void printGame(Game* game);

#endif
