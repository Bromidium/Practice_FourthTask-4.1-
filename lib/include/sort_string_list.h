/*
универсальные функции сортировки и инверсии списков
Теплых Семён Сергеевич
МК-101
*/
#ifndef _SORT_STRING_LIST_
#define _SORT_STRING_LIST_

#include "string_list.h"
#include <stddef.h>

#define OFFSET_OF(TypeName, entryName)  \
    (unsigned char*)&((TypeName*)0)->entryName

#define GET_CONTENT_RECORD(TypeName, entryName, addr)    \
    ((TypeName*)((unsigned char*)addr - OFFSET_OF(TypeName, entryName)))

void ReverseList(ListEntry* head, size_t offset);
void SortStringListBubble(ListEntry* head, size_t offset);
void SortStringListQuick(ListEntry* head, size_t offset);
void SyncOrder(ListEntry* src_head, size_t src_offset,
    ListEntry* dst_head, size_t dst_offset);

#endif  //_SORT_STRING_LIST_