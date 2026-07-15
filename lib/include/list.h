/*
базовые операции с двусвязным списком
Теплых Семён Сергеевич
МК-101
*/
#ifndef LIST_H
#define LIST_H

#include <stddef.h>

typedef struct _ListEntry {
    struct _ListEntry* next;
    struct _ListEntry* prev;
} ListEntry;

void InitList(ListEntry* head);
void InsertTailList(ListEntry* head, ListEntry* newEntry);
void InsertHead(ListEntry* head, ListEntry* newEntry);
void RemoveEntry(ListEntry* entry);
void FreeList(ListEntry* head);
ListEntry* GetNextEntry(ListEntry* entry);
ListEntry* GetPrevEntry(ListEntry* entry);

#endif  // LIST_H