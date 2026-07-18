/*
тесты для операций со списками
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
    pool = CreateMemPool(sizeof(StringListEntry), 10);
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

// тест 4: вставка в хвост и подсчет
void test_insert_and_count(void) {
    const char* data[] = { "first", "second", "third" };
    for (int i = 0; i < 3; i++) {
        StringListEntry* node = CreateAndInitNewStringListEntry(pool, (char*)data[i], heads);
        AddStringToAllLists(node, heads);
    }

    ListEntry* curr = heads[0].next;
    for (int i = 0; i < 3; i++) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, initOrderEntry));
        TEST_ASSERT_EQUAL_STRING(data[i], node->value);
        curr = curr->next;
    }
    TEST_ASSERT_EQUAL_PTR(&heads[0], curr);
}

// тест 5: удаление элемента
void test_remove(void) {
    const char* data[] = { "a", "b", "c" };
    StringListEntry* nodes[3];
    for (int i = 0; i < 3; i++) {
        nodes[i] = CreateAndInitNewStringListEntry(pool, (char*)data[i], heads);
        AddStringToAllLists(nodes[i], heads);
    }

    RemoveStringFromAllLists(nodes[1]);
    FreeStringListEntry(pool, nodes[1]);

    ListEntry* curr = heads[0].next;
    StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, initOrderEntry));
    TEST_ASSERT_EQUAL_STRING("a", node->value);
    curr = curr->next;
    node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, initOrderEntry));
    TEST_ASSERT_EQUAL_STRING("c", node->value);
    curr = curr->next;
    TEST_ASSERT_EQUAL_PTR(&heads[0], curr);
}

// тест 6: инверсия списка
void test_reverse(void) {
    const char* data[] = { "one", "two", "three" };
    for (int i = 0; i < 3; i++) {
        StringListEntry* node = CreateAndInitNewStringListEntry(pool, (char*)data[i], heads);
        AddStringToAllLists(node, heads);
    }

    ReverseList(&heads[1], offsetof(StringListEntry, reverseOrderEntry));

    ListEntry* curr = heads[1].next;
    for (int i = 2; i >= 0; i--) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, reverseOrderEntry));
        TEST_ASSERT_EQUAL_STRING(data[i], node->value);
        curr = curr->next;
    }
    TEST_ASSERT_EQUAL_PTR(&heads[1], curr);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_insert_and_count);
    RUN_TEST(test_remove);
    RUN_TEST(test_reverse);
    return UNITY_END();
}