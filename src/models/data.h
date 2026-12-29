#ifndef DATA_HEADER
#define DATA_HEADER

#include "array.h"

typedef struct Data {
    Array* teams;
    Array* games;
    Array* matches;
    Array* players;
} Data;

#endif
