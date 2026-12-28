#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "screen-manager.h"
#include "../models/context.h"
#include "../models/screen-types.h"
#include "screen.h"
#include "main-screen.h"

static Screen determineScreen(Context* context) {

    switch (context->screenType) {
        case MAIN_SCREEN:
            return runMainScreen;

        default:
            fprintf(stderr, "Invalid Screen type selected! %d not found.\n", context->screenType);
            exit(1);
    }
}

static void clearScreen() {
    #ifdef linux
    system("clear");
    #else
    system("cls");
    #endif
}



void runUI(Context* context) {
    while (true) {
        Screen screen = determineScreen(context);
        screen(context);
        clearScreen();
    }
}


