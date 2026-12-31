#ifndef ARRAY_HEADER
#define ARRAY_HEADER

typedef struct Array Array;

/**
 * Add an item to an existing array. It will fail, if the 
 * array is NULL.
 */
void array_add(Array* array, void* item);

/**
 * remove an item at give index and copies all items after
 * it one index forward to fill the gap.
 */
void array_remove(Array* array, int index);

/**
 * get item at given index. Throws error, if index is out
 * of bounds.
 */
void* array_get(Array* array, int index);

/**
 * Creates new empty array
 */
Array* array_create();

/**
 * Deleting array object and its array. Not deleting items
 * inside of that array.
 */
void array_delete(Array* array);

/**
 * Getting the number of items stored inside given array
 */
int array_size(Array* array);

/**
 * Sorting all items with qsort
 */
void array_sort(Array* array, size_t itemSize, int (*comparator)(const void*, const void*));

#endif
