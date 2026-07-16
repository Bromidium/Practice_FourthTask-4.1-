/*
реализация алгоритмов сортировки через перелинковку с использованием offset
Теплых Семён Сергеевич
МК-101
*/
#include <string.h>
#include <stddef.h>
#include "sort_string_list.h"

void ReverseList(ListEntry* head, size_t offset) {
    (void)offset; // подавляем предупреждение компилятора

    ListEntry* curr = head->next;
    while (curr != head) {
        ListEntry* next = curr->next;
        curr->next = curr->prev;
        curr->prev = next;
        curr = next;
    }
    ListEntry* tmp = head->next;
    head->next = head->prev;
    head->prev = tmp;
}

void SortStringListBubble(ListEntry* head, size_t offset) {
    if (head->next == head || head->next->next == head) return;

    int swapped = 1;
    while (swapped) {
        swapped = 0;
        ListEntry* curr = head->next;
        while (curr->next != head) {
            StringListEntry* a = (StringListEntry*)((char*)curr - offset);
            StringListEntry* b = (StringListEntry*)((char*)curr->next - offset);

            size_t len_a = strlen(a->value);
            size_t len_b = strlen(b->value);

            if (len_a > len_b) {
                ListEntry* a_prev = curr->prev;
                ListEntry* b_next = curr->next->next;

                a_prev->next = curr->next;
                curr->next->prev = a_prev;

                curr->next->next = curr;
                curr->prev = curr->next;

                curr->next = b_next;
                b_next->prev = curr;

                // обновляем curr чтобы не пропустить сравнение
                curr = a_prev->next;
                swapped = 1;
            }
            else {
                curr = curr->next;
            }
        }
    }
}

static void QuickSortImpl(ListEntry* head, size_t offset) {
    if (head->next == head || head->next->next == head) return;

    ListEntry* pivot_node = head->next;
    RemoveEntry(pivot_node);

    StringListEntry* pivot_data = (StringListEntry*)((char*)pivot_node - offset);

    ListEntry less_head, ge_head;
    InitList(&less_head);
    InitList(&ge_head);

    while (head->next != head) {
        ListEntry* curr = head->next;
        RemoveEntry(curr);

        StringListEntry* curr_data = (StringListEntry*)((char*)curr - offset);

        if (strcmp(curr_data->value, pivot_data->value) < 0) {
            curr->prev = less_head.prev;
            curr->next = &less_head;
            less_head.prev->next = curr;
            less_head.prev = curr;
        }
        else {
            curr->prev = ge_head.prev;
            curr->next = &ge_head;
            ge_head.prev->next = curr;
            ge_head.prev = curr;
        }
    }

    QuickSortImpl(&less_head, offset);
    QuickSortImpl(&ge_head, offset);

    if (less_head.next != &less_head) {
        head->next = less_head.next;
        less_head.next->prev = head;
        head->prev = less_head.prev;
        less_head.prev->next = head;
    }
    else {
        head->next = pivot_node;
        pivot_node->prev = head;
    }

    ListEntry* tail_of_less = (less_head.next != &less_head) ? less_head.prev : head;
    tail_of_less->next = pivot_node;
    pivot_node->prev = tail_of_less;

    if (ge_head.next != &ge_head) {
        pivot_node->next = ge_head.next;
        ge_head.next->prev = pivot_node;
        head->prev = ge_head.prev;
        ge_head.prev->next = head;
    }
    else {
        pivot_node->next = head;
        head->prev = pivot_node;
    }
}

void SortStringListQuick(ListEntry* head, size_t offset) {
    QuickSortImpl(head, offset);
}

void SyncOrder(ListEntry* src_head, size_t src_offset,
    ListEntry* dst_head, size_t dst_offset) {
    // очищаем dst список
    while (dst_head->next != dst_head) {
        RemoveEntry(dst_head->next);
    }

    // проходим по src и добавляем в dst в том же порядке
    ListEntry* curr = src_head->next;
    while (curr != src_head) {
        StringListEntry* node = (StringListEntry*)((char*)curr - src_offset);
        ListEntry* dst_entry = (ListEntry*)((char*)node + dst_offset);
        InsertTailList(dst_head, dst_entry);
        curr = curr->next;
    }
}