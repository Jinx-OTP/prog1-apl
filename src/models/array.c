#include <stdio.h>
#include <stdlib.h>

#include "array.h"
#include "../debug.h"

typedef struct Array {
    int size;
    int itemSize;
    void** items;
} Array;

void array_add(Array* array, void* item) {
    if (NULL == array) {
        DEBUG_PRINT("Cannot add item to NULL Array!");
    }
    if (NULL == array->items) {
        array->size = 1;
        array->items = malloc(array->itemSize);
    } else {
        ++array->size;
        Array* tmp = realloc(array->items, array->size * array->itemSize);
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
    array->items = realloc(array->items, array->size * array->itemSize);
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

Array* array_create(int itemSize) {
    if (0 >= itemSize) {
        fprintf(stderr, "Cannot create array which items have 0 or less bytes!\n");
    }
    Array* array = calloc(1, itemSize);
    array->itemSize = itemSize;
    return array;
}

void* array_delete(Array* array) {
    if (NULL == array) {
        return;
    }
    if (NULL != array->items) {
        for (int index = 0; index < array->size; ++index) {
            free(array->items[index]);
        }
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
