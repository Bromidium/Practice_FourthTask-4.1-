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