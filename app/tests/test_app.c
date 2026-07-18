/*
интеграционный тест всей программы
Теплых Семён Сергеевич
МК-101
*/
#include "unity.h"
#include "string_list.h"
#include "sort_string_list.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

void test_grade_4_scenario(void) {
    MemPool* pool = CreateMemPool(sizeof(StringListEntry), 50);
    TEST_ASSERT_NOT_NULL(pool);

    ListEntry heads[6];
    for (int i = 0; i < 6; i++) {
        InitList(&heads[i]);
    }

    int current_size = 100;

    // генерируем большой список
    GenerateRandomStringList(pool, heads, current_size);

    // сортируем
    SortStringListBubble(&heads[2], offsetof(StringListEntry, sortByLen));
    SortStringListQuick(&heads[4], offsetof(StringListEntry, quickSort));

    // удаляем половину элементов
    int to_remove = current_size / 2;
    ListEntry* curr = heads[0].next;
    for (int i = 0; i < to_remove && curr != &heads[0]; i++) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, initOrderEntry));
        curr = curr->next;
        RemoveStringFromAllLists(node);
        FreeStringListEntry(pool, node);
    }

    int remaining = 0;
    curr = heads[0].next;
    while (curr != &heads[0]) {
        remaining++;
        curr = curr->next;
    }
    TEST_ASSERT_EQUAL_INT(current_size / 2, remaining);

    // добавляем новых элементов в 3 раза больше
    int new_add = remaining * 3;
    GenerateRandomStringList(pool, heads, new_add);

    int final_count = 0;
    curr = heads[0].next;
    while (curr != &heads[0]) {
        final_count++;
        curr = curr->next;
    }
    TEST_ASSERT_EQUAL_INT(remaining + new_add, final_count);

    // снова сортируем (проверка что realloc не сломал указатели)
    SortStringListBubble(&heads[2], offsetof(StringListEntry, sortByLen));
    SortStringListQuick(&heads[4], offsetof(StringListEntry, quickSort));

    // проверяем что сортировка работает
    curr = heads[2].next;
    int prev_len = -1;
    while (curr != &heads[2]) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, sortByLen));
        TEST_ASSERT_GREATER_OR_EQUAL_INT(prev_len, (int)strlen(node->value));
        prev_len = (int)strlen(node->value);
        curr = curr->next;
    }

    // очистка
    curr = heads[0].next;
    while (curr != &heads[0]) {
        StringListEntry* node = (StringListEntry*)((char*)curr - offsetof(StringListEntry, initOrderEntry));
        curr = curr->next;
        RemoveStringFromAllLists(node);
        FreeStringListEntry(pool, node);
    }
    DestroyMemPool(pool);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_grade_4_scenario);
    return UNITY_END();
}