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