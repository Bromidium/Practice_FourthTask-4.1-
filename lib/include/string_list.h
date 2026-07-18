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

MemPool* CreateMemPool(size_t elem_size, size_t initial_count);
void DestroyMemPool(MemPool* pool);
StringListEntry* AllocNode(MemPool* pool, ListEntry heads[]);
void FreeNode(MemPool* pool, StringListEntry* node);

StringListEntry* CreateAndInitNewStringListEntry(MemPool* pool, char* str, ListEntry heads[]);
void FreeStringListEntry(MemPool* pool, StringListEntry* entry);
void AddStringToAllLists(StringListEntry* entry, ListEntry heads[]);
void RemoveStringFromAllLists(StringListEntry* entry);
void GenerateRandomStringList(MemPool* pool, ListEntry heads[], unsigned int size);

#endif  // STRING_LIST_H