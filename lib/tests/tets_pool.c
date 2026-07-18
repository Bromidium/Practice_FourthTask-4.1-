/*
тесты для пула памяти и аллокатора
Теплых Семён Сергеевич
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
    pool = CreateMemPool(sizeof(StringListEntry), 3);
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

// тест 1: переиспользование памяти из freeList
void test_pool_reuse(void) {
    StringListEntry* node1 = AllocNode(pool, heads);
    TEST_ASSERT_NOT_NULL(node1);
    FreeNode(pool, node1);

    StringListEntry* node2 = AllocNode(pool, heads);
    TEST_ASSERT_EQUAL_PTR(node1, node2);
    FreeNode(pool, node2);
}

// тест 2: корректность работы после realloc
void test_pool_realloc_fixup(void) {
    const char* data[] = { "one", "two", "three", "four", "five" };
    for (int i = 0; i < 5; i++) {
        StringListEntry* node = CreateAndInitNewStringListEntry(pool, (char*)data[i], heads);
        AddStringToAllLists(node, heads);
    }

    ListEntry* curr = heads[0].next;
    for (int i = 0; i < 5; i++) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, initOrderEntry));
        TEST_ASSERT_EQUAL_STRING(data[i], node->value);
        curr = curr->next;
    }
    TEST_ASSERT_EQUAL_PTR(&heads[0], curr);
}

// тест 3: целостность двусвязных связей после realloc
void test_pool_realloc_links(void) {
    for (int i = 0; i < 5; i++) {
        char buf[10];
        sprintf(buf, "str%d", i);
        StringListEntry* node = CreateAndInitNewStringListEntry(pool, buf, heads);
        AddStringToAllLists(node, heads);
    }

    ListEntry* curr = heads[0].next;
    int count = 0;
    while (curr != &heads[0]) {
        count++;
        // Проверяем, что prev и next указывают друг на друга
        TEST_ASSERT_EQUAL_PTR(curr->next->prev, curr);
        curr = curr->next;
    }
    TEST_ASSERT_EQUAL_INT(5, count);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_pool_reuse);
    RUN_TEST(test_pool_realloc_fixup);
    RUN_TEST(test_pool_realloc_links);
    return UNITY_END();
}