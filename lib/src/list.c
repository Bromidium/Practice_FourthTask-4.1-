/*
реализация базовых операций списка
Теплых Семён Сергеевич
МК-101
*/
#include <stddef.h>
#include "list.h"

void InitList(ListEntry* head) {
    head->next = head;
    head->prev = head;
}

ListEntry* GetNextEntry(ListEntry* entry) {
    return entry->next;
}

ListEntry* GetPrevEntry(ListEntry* entry) {
    return entry->prev;
}