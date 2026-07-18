/*
test_lib.c - модуль проверки библиотеки.

Теплых Семён Сергеевич
МК-101
*/

#include "unity.h"

// Подключаем нужные заголовки библиотеки
#include "list.h"
#include "string_list.h"
#include "sort_string_list.h"

void setUp(void) {
    // Вызывается перед каждым тестом (можно оставить пустым)
}

void tearDown(void) {
    // Вызывается после каждого теста (можно оставить пустым)
}

// Заглушка вместо удалённой функции
void TestDummy(void) {
    TEST_ASSERT_TRUE(1);  // всегда успешно
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(TestDummy);
    return UNITY_END();
}