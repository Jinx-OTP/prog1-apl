#ifndef PLAYER_SCREEN_REPRESENTATION_LOGIC_HEADER
#define PLAYER_SCREEN_REPRESENTATION_LOGIC_HEADER

#include "../../models/array.h"
#include "../../models/context.h"
#include "../../models/match.h"
#include "../../models/game.h"

typedef struct GameMatch {
    Game* game;
    Match* match;
} GameMatch;

Array* getOrderedMatches(Context* context, MatchType type);
void validatePlayerScreenSelection(Context* context);

#endif
