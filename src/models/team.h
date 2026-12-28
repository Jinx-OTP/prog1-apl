#ifndef TEAM_HEADER
#define TEAM_HEADER

#include "array.h"

typedef struct Team {
    int id;
    char* name;
    Array* games;
} Team;

#endif
