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

    int current_size = 100;

    for (int iter = 0; iter < 3; iter++) {
        printf("iteration %d, adding %d elements\n", iter, current_size);

        GenerateRandomStringList(pool, heads, current_size);
        printf("total elements: %d\n", CountList(&heads[0]));

        printf("\nfirst 5 elements (original order):\n");
        PrintList(&heads[0], offsetof(StringListEntry, initOrderEntry), 5);

        SortStringListBubble(&heads[2], offsetof(StringListEntry, sortByLen));
        SyncOrder(&heads[2], offsetof(StringListEntry, sortByLen),
            &heads[3], offsetof(StringListEntry, reverseSortByLen));
        ReverseList(&heads[3], offsetof(StringListEntry, reverseSortByLen));

        SortStringListQuick(&heads[4], offsetof(StringListEntry, quickSort));
        SyncOrder(&heads[4], offsetof(StringListEntry, quickSort),
            &heads[5], offsetof(StringListEntry, reverseQuickSort));
        ReverseList(&heads[5], offsetof(StringListEntry, reverseQuickSort));

        ReverseList(&heads[1], offsetof(StringListEntry, reverseOrderEntry));

        printf("\nfirst 5 elements (sorted by length):\n");
        PrintList(&heads[2], offsetof(StringListEntry, sortByLen), 5);

        printf("\nfirst 5 elements (reverse sorted by length):\n");
        PrintList(&heads[3], offsetof(StringListEntry, reverseSortByLen), 5);

        printf("\nfirst 5 elements (sorted lexicographically):\n");
        PrintList(&heads[4], offsetof(StringListEntry, quickSort), 5);

        int to_remove = current_size / 2;
        ListEntry* curr = heads[0].next;
        for (int i = 0; i < to_remove && curr != &heads[0]; i++) {
            StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, initOrderEntry));
            curr = curr->next;
            RemoveStringFromAllLists(node);
            FreeStringListEntry(pool, node);
        }

        printf("\nremoved half, remaining: %d\n", CountList(&heads[0]));

        int new_add = CountList(&heads[0]) * 3;
        GenerateRandomStringList(pool, heads, new_add);
        printf("added new elements, total: %d\n\n", CountList(&heads[0]));

        current_size = CountList(&heads[0]);
    }

    // финальная очистка памяти
    ListEntry* curr = heads[0].next;
    while (curr != &heads[0]) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, initOrderEntry));
        curr = curr->next;
        RemoveStringFromAllLists(node);
        FreeStringListEntry(pool, node);
    }

    DestroyMemPool(pool);
    printf("test completed successfully\n");

    printf("pool created successfully\n");
    printf("initial capacity: 50 elements\n");

    DestroyMemPool(pool);
    printf("test completed successfully\n");

    return 0;
}