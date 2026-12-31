#include <stdio.h>
#include <stdlib.h>

#include "array.h"
#include "../debug.h"

typedef struct Array {
    int size;
    void** items;
} Array;

void array_add(Array* array, void* item) {
    if (NULL == array) {
        DEBUG_PRINT("Cannot add item to NULL Array!");
    }
    if (NULL == array->items) {
        array->size = 1;
        array->items = malloc(sizeof(void*));
    } else {
        ++array->size;
        void** tmp = realloc(array->items, array->size * sizeof(void*));
        if (NULL == tmp) {
            DEBUG_PRINT("No memory available!\n");
            exit(1);
        }
        array->items = tmp;
    }
    array->items[array->size - 1] = item;
}

void array_remove(Array* array, int index) {
    if (NULL == array || 0 == array->size) {
        DEBUG_PRINT("Nothing to be deleted in null array.");
        return;
    }
    for (int iterator = index; iterator < array->size - 1; ++iterator) {
        array->items[iterator] = array->items[iterator + 1];
    }
    --array->size;
    // no null check necessary due to array being shortened
    array->items = realloc(array->items, array->size * sizeof(void*));
}

void* array_get(Array* array, int index) {
    if (NULL == array) {
        DEBUG_PRINT("Cannot retrieve item on NULL array.\n");
        return NULL;
    }
    if (index >= array->size || 0 > index) {
        fprintf(stderr, "Index out of Bounds! (array_get)\n");
        exit(1);
    }
    return array->items[index];
}

Array* array_create() {
    Array* array = calloc(1, sizeof(Array));
    return array;
}

void array_delete(Array* array) {
    if (NULL == array) {
        return;
    }
    if (NULL != array->items) {
        free(array->items);
    }
    free(array);
}

int array_size(Array* array) {
    if (NULL == array) {
        DEBUG_PRINT("Null array has size 0.\n");
        return 0;
    }
    return array->size;
}

void array_sort(Array* array, size_t itemSize, int (*compare)(const void*, const void*)) {
    qsort(array->items, array->size, itemSize, compare);
}
