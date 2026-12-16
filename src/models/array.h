#ifndef ARRAY_HEADER
#define ARRAY_HEADER

typedef struct Array Array;

void array_add(Array* array, void* item);
void array_remove(Array* array, int index);
void* array_get(Array* array, int index);
Array* array_create(int itemSize);
void* array_delete(Array* array);
int array_size(Array* array);

#endif
