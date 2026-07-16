/*
реализация аллокатора и операций со строками
Теплых Семён Сергеевич
МК-101
*/
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include "string_list.h"

static void FixPointer(void** ptr, void* old_base, size_t old_size, ptrdiff_t delta) {
    if (*ptr && (char*)*ptr >= (char*)old_base && (char*)*ptr < (char*)old_base + old_size) {
        *ptr = (void*)((char*)*ptr + delta);
    }
}

MemPool* CreateMemPool(size_t elem_size, size_t initial_count) {
    MemPool* pool = (MemPool*)malloc(sizeof(MemPool));
    if (!pool) return NULL;

    pool->elem_size = elem_size;
    pool->capacity = elem_size * initial_count;
    pool->boundary = 0;
    pool->base = malloc(pool->capacity);

    if (!pool->base) {
        free(pool);
        return NULL;
    }

    InitList(&pool->freeList);
    InitList(&pool->allList);
    return pool;
}

void DestroyMemPool(MemPool* pool) {
    if (pool) {
        free(pool->base);
        free(pool);
    }
}

StringListEntry* AllocNode(MemPool* pool, ListEntry heads[]) {
    StringListEntry* node = NULL;

    // сначала берем из списка свободных
    if (pool->freeList.next != &pool->freeList) {
        node = (StringListEntry*)((char*)pool->freeList.next - offsetof(StringListEntry, poolEntry));
        RemoveEntry(&node->poolEntry);
        // возвращаем узел обратно в список всех узлов
        InsertTailList(&pool->allList, &node->poolEntry);
        return node;
    }

    // если свободных нет, проверяем границу
    if (pool->boundary + pool->elem_size > pool->capacity) {
        size_t new_capacity = pool->capacity * 2;
        void* old_base = pool->base;
        size_t old_size = pool->capacity;

        void* new_base = realloc(pool->base, new_capacity);
        if (!new_base) return NULL;

        ptrdiff_t delta = (char*)new_base - (char*)old_base;
        pool->base = new_base;
        pool->capacity = new_capacity;

        if (delta != 0) {
            // обновляем головы списков
            for (int i = 0; i < 6; i++) {
                FixPointer((void**)&heads[i].prev, old_base, old_size, delta);
                FixPointer((void**)&heads[i].next, old_base, old_size, delta);
            }
            FixPointer((void**)&pool->freeList.prev, old_base, old_size, delta);
            FixPointer((void**)&pool->freeList.next, old_base, old_size, delta);
            FixPointer((void**)&pool->allList.prev, old_base, old_size, delta);
            FixPointer((void**)&pool->allList.next, old_base, old_size, delta);

            // обходим занятые узлы
            ListEntry* curr = pool->allList.next;
            while (curr != &pool->allList) {
                StringListEntry* n = (StringListEntry*)((char*)curr - offsetof(StringListEntry, poolEntry));

                FixPointer((void**)&n->initOrderEntry.prev, old_base, old_size, delta);
                FixPointer((void**)&n->initOrderEntry.next, old_base, old_size, delta);
                FixPointer((void**)&n->reverseOrderEntry.prev, old_base, old_size, delta);
                FixPointer((void**)&n->reverseOrderEntry.next, old_base, old_size, delta);
                FixPointer((void**)&n->sortByLen.prev, old_base, old_size, delta);
                FixPointer((void**)&n->sortByLen.next, old_base, old_size, delta);
                FixPointer((void**)&n->reverseSortByLen.prev, old_base, old_size, delta);
                FixPointer((void**)&n->reverseSortByLen.next, old_base, old_size, delta);
                FixPointer((void**)&n->quickSort.prev, old_base, old_size, delta);
                FixPointer((void**)&n->quickSort.next, old_base, old_size, delta);
                FixPointer((void**)&n->reverseQuickSort.prev, old_base, old_size, delta);
                FixPointer((void**)&n->reverseQuickSort.next, old_base, old_size, delta);
                FixPointer((void**)&n->poolEntry.prev, old_base, old_size, delta);
                FixPointer((void**)&n->poolEntry.next, old_base, old_size, delta);

                // переходим по уже обновленному указателю
                curr = n->poolEntry.next;
            }

            // обходим свободные узлы чтобы обновить их ссылки
            curr = pool->freeList.next;
            while (curr != &pool->freeList) {
                StringListEntry* n = (StringListEntry*)((char*)curr - offsetof(StringListEntry, poolEntry));
                FixPointer((void**)&n->poolEntry.prev, old_base, old_size, delta);
                FixPointer((void**)&n->poolEntry.next, old_base, old_size, delta);
                curr = n->poolEntry.next;
            }
        }
    }

    node = (StringListEntry*)((char*)pool->base + pool->boundary);
    pool->boundary += pool->elem_size;

    InsertTailList(&pool->allList, &node->poolEntry);
    return node;
}

void FreeNode(MemPool* pool, StringListEntry* node) {
    if (!node) return;
    RemoveEntry(&node->poolEntry);
    InsertHead(&pool->freeList, &node->poolEntry);
}

StringListEntry* CreateAndInitNewStringListEntry(MemPool* pool, char* str, ListEntry heads[]) {
    StringListEntry* entry = AllocNode(pool, heads);
    if (!entry) return NULL;

    size_t len = strlen(str) + 1;
    entry->value = (char*)malloc(len);
    if (!entry->value) {
        FreeNode(pool, entry);
        return NULL;
    }
    strcpy(entry->value, str);
    return entry;
}

void FreeStringListEntry(MemPool* pool, StringListEntry* entry) {
    if (entry) {
        if (entry->value) {
            free(entry->value);
            entry->value = NULL;
        }
        FreeNode(pool, entry);
    }
}

void AddStringToAllLists(StringListEntry* entry, ListEntry heads[]) {
    ListEntry* entries[] = {
        &entry->initOrderEntry, &entry->reverseOrderEntry, &entry->sortByLen,
        &entry->reverseSortByLen, &entry->quickSort, &entry->reverseQuickSort
    };
    for (int i = 0; i < 6; i++) {
        InsertTailList(&heads[i], entries[i]);
    }
}

void RemoveStringFromAllLists(StringListEntry* entry) {
    ListEntry* entries[] = {
        &entry->initOrderEntry, &entry->reverseOrderEntry, &entry->sortByLen,
        &entry->reverseSortByLen, &entry->quickSort, &entry->reverseQuickSort
    };
    for (int i = 0; i < 6; i++) {
        RemoveEntry(entries[i]);
    }
}

void GenerateRandomStringList(MemPool* pool, ListEntry heads[], unsigned int size) {
    for (unsigned int i = 0; i < size; i++) {
        int len = rand() % 15 + 3;
        char* str = (char*)malloc(len + 1);
        if (!str) continue;

        for (int j = 0; j < len; j++) {
            str[j] = 'a' + rand() % 26;
        }
        str[len] = '\0';

        StringListEntry* node = CreateAndInitNewStringListEntry(pool, str, heads);
        if (node) {
            AddStringToAllLists(node, heads);
        }
        free(str);
    }
}