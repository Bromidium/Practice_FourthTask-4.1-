/*
структуры для хранения строк и управления памятью
Теплых Семён Сергеевич
МК-101
*/

#ifndef STRING_LIST_H
#define STRING_LIST_H

#include "list.h"
#include <stddef.h>

typedef struct _StringListEntry {
    char* value;
    ListEntry initOrderEntry;
    ListEntry reverseOrderEntry;
    ListEntry sortByLen;
    ListEntry reverseSortByLen;
    ListEntry quickSort;
    ListEntry reverseQuickSort;
    ListEntry poolEntry; // для аллокатора чтобы отслеживать все блоки
} StringListEntry;

typedef struct _MemPool {
    void* base;
    size_t capacity;
    size_t boundary;
    size_t elem_size;
    ListEntry freeList;
    ListEntry allList;
} MemPool;

#endif  // STRING_LIST_H