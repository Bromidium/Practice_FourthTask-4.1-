/*
главный файл с демонстрацией работы
Теплых Семён Сергеевич
МК-101
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <stddef.h>
#include "string_list.h"
#include "sort_string_list.h"

static int CountList(ListEntry* head) {
    int count = 0;
    ListEntry* curr = head->next;
    while (curr != head) {
        count++;
        curr = curr->next;
    }
    return count;
}

int main() {
    srand((unsigned int)time(NULL));

    printf("creating memory pool...\n");
    MemPool* pool = CreateMemPool(sizeof(StringListEntry), 50);
    if (!pool) {
        printf("error: failed to create memory pool\n");
        return 1;
    }

    ListEntry heads[6];
    for (int i = 0; i < 6; i++) {
        InitList(&heads[i]);
    }

    printf("pool created successfully\n");
    printf("initial capacity: 50 elements\n");

    DestroyMemPool(pool);
    printf("test completed successfully\n");

    return 0;
}