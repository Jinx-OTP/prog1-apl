#include <stdio.h>

#include "data-access/data-access.h"
#include "models/context.h"
#include "ui/screen-manager.h"

int main() {
    #ifdef TEST
    #include "tests/tests.h"
    runAllTests();
    return 0;
    #endif
    // todo load data from save file

    Context context;
    context.screenType = MAIN_SCREEN;
    context.data = NULL;
    loadAllData(&context);
    
    runUI(&context);
    
}
