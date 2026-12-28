#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data-access.h"

#include "../debug.h"
#include "../models/context.h"


void loadAllData(Context* context) {
    if (NULL != context->data) {
        DEBUG_PRINT("Tried to load data, but was already loaded!\n");
        return;
    }
    #ifdef MOCK
    #include "mock-data-loader.h"
    loadMockData(context);
    return;
    #endif
}

