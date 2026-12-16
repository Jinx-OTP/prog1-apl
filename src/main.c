#include <stdio.h>


int main() {
    #ifdef TEST
    #include "tests/tests.h"
    runAllTests();
    #endif
}
