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

static void PrintList(ListEntry* head, size_t offset, int max_count) {
    int count = 0;
    ListEntry* curr = head->next;
    while (curr != head && count < max_count) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offset);
        printf("  %s\n", node->value);
        curr = curr->next;
        count++;
    }
    if (count >= max_count) {
        printf("  ... (showing first %d elements)\n", max_count);
    }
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

    printf("demonstrating memory reuse from freeList:\n");
    StringListEntry* test_node1 = AllocNode(pool, heads);
    if (!test_node1) {
        printf("error: allocation failed\n");
        return 1;
    }
    printf("  allocated node 1 at address: %p\n", (void*)test_node1);

    FreeNode(pool, test_node1);

    StringListEntry* test_node2 = AllocNode(pool, heads);
    if (!test_node2) {
        printf("error: allocation failed\n");
        return 1;
    }
    printf("  allocated node 2 at address: %p\n", (void*)test_node2);

    if (test_node1 == test_node2) {
        printf("  success: addresses match, memory was reused\n\n");
    }
    else {
        printf("  warning: addresses differ\n\n");
    }

    FreeNode(pool, test_node2);

    printf("pool created successfully\n");
    printf("initial capacity: 50 elements\n");

    DestroyMemPool(pool);
    printf("test completed successfully\n");

    return 0;
}