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

void InsertTailList(ListEntry* head, ListEntry* newEntry) {
    newEntry->prev = head->prev;
    newEntry->next = head;
    head->prev->next = newEntry;
    head->prev = newEntry;
}

void InsertHead(ListEntry* head, ListEntry* newEntry) {
    newEntry->next = head->next;
    newEntry->prev = head;
    head->next->prev = newEntry;
    head->next = newEntry;
}

void RemoveEntry(ListEntry* entry) {
    entry->prev->next = entry->next;
    entry->next->prev = entry->prev;
    entry->next = NULL;
    entry->prev = NULL;
}

void FreeList(ListEntry* head) {
    ListEntry* curr = head->next;
    while (curr != head) {
        ListEntry* next = curr->next;
        RemoveEntry(curr);
        curr = next;
    }
}