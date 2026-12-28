#ifndef CONTEXT_HEADER
#define CONTEXT_HEADER

#include "screen-types.h"
#include "screen-selection.h"
#include "data.h"

typedef struct Context {
    ScreenTypes screenType;
    ScreenSelection* screenSelection;
    Data* data;
} Context;


#endif
