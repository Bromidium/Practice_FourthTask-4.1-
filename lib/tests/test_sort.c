/*
тесты для сортировок
Теплых Семмён Сергеевич
МК-101
*/
#include "unity.h"
#include "string_list.h"
#include "sort_string_list.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static MemPool* pool;
static ListEntry heads[6];

void setUp(void) {
    pool = CreateMemPool(sizeof(StringListEntry), 50);
    for (int i = 0; i < 6; i++) {
        InitList(&heads[i]);
    }
}

void tearDown(void) {
    // Освобождаем все узлы из allList
    ListEntry* curr = pool->allList.next;
    while (curr != &pool->allList) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, poolEntry));
        ListEntry* next_safe = node->poolEntry.next;
        if (node->value) {
            free(node->value);
            node->value = NULL;
        }
        FreeNode(pool, node);
        curr = next_safe;
    }
    DestroyMemPool(pool);
}

// тест 7: пузырьковая сортировка по длине (возрастание)
void test_bubble_sort_len(void) {
    const char* data[] = { "longest", "short", "tiny", "medium" };
    int order[] = { 2, 0, 3, 1 }; // tiny, longest, medium, short
    for (int i = 0; i < 4; i++) {
        StringListEntry* node = CreateAndInitNewStringListEntry(pool, (char*)data[order[i]], heads);
        AddStringToAllLists(node, heads);
    }

    SortStringListBubble(&heads[2], offsetof(StringListEntry, sortByLen));

    ListEntry* curr = heads[2].next;
    int prev_len = -1;
    while (curr != &heads[2]) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, sortByLen));
        int len = (int)strlen(node->value);
        TEST_ASSERT_GREATER_OR_EQUAL_INT(prev_len, len);
        prev_len = len;
        curr = curr->next;
    }
}

// тест 8: быстрая сортировка лексикографическая (по алфавиту)
void test_quick_sort_lex(void) {
    const char* data[] = { "apple", "banana", "cherry", "date" };
    // Добавляем в обратном порядке: date, cherry, banana, apple
    for (int i = 3; i >= 0; i--) {
        StringListEntry* node = CreateAndInitNewStringListEntry(pool, (char*)data[i], heads);
        AddStringToAllLists(node, heads);
    }

    SortStringListQuick(&heads[4], offsetof(StringListEntry, quickSort));

    ListEntry* curr = heads[4].next;
    const char* prev_str = "";
    while (curr != &heads[4]) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, quickSort));
        TEST_ASSERT_GREATER_OR_EQUAL_INT(0, strcmp(node->value, prev_str));
        prev_str = node->value;
        curr = curr->next;
    }
}

// тест 9: синхронизация порядка (SyncOrder)
void test_sync_order(void) {
    const char* data[] = { "apple", "banana", "cherry" };
    for (int i = 0; i < 3; i++) {
        StringListEntry* node = CreateAndInitNewStringListEntry(pool, (char*)data[i], heads);
        AddStringToAllLists(node, heads);
    }

    SyncOrder(&heads[0], offsetof(StringListEntry, initOrderEntry),
        &heads[2], offsetof(StringListEntry, sortByLen));

    ListEntry* curr = heads[2].next;
    for (int i = 0; i < 3; i++) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, sortByLen));
        TEST_ASSERT_EQUAL_STRING(data[i], node->value);
        curr = curr->next;
    }
    TEST_ASSERT_EQUAL_PTR(&heads[2], curr);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_bubble_sort_len);
    RUN_TEST(test_quick_sort_lex);
    RUN_TEST(test_sync_order);
    return UNITY_END();
}