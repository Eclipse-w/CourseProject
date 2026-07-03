#include "list.h"
#include <stdlib.h>
#include <string.h>

void list_init(List *list) {
    list->head = list->tail = NULL;
    list->size = 0;
}

void list_destroy(List *list) {
    ListNode *cur = list->head;
    while (cur) {
        ListNode *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    list->head = list->tail = NULL;
    list->size = 0;
}

void list_insert(List *list, StudentRecord *rec) {
    ListNode *node = (ListNode*)malloc(sizeof(ListNode));
    node->record = rec;
    node->next = NULL;
    node->prev = list->tail;
    if (list->tail) list->tail->next = node;
    else list->head = node;
    list->tail = node;
    list->size++;
}

int list_delete(List *list, const char *id, const char *course_id) {
    char key[64];
    sprintf(key, "%s#%s", id, course_id);
    ListNode *cur = list->head;
    while (cur) {
        char k[64];
        make_key(cur->record, k);
        if (strcmp(k, key) == 0) {
            if (cur->prev) cur->prev->next = cur->next;
            else list->head = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
            else list->tail = cur->prev;
            free(cur);
            list->size--;
            return 1;
        }
        cur = cur->next;
    }
    return 0;
}

StudentRecord* list_search(List *list, const char *id, const char *course_id) {
    char key[64];
    sprintf(key, "%s#%s", id, course_id);
    ListNode *cur = list->head;
    while (cur) {
        char k[64];
        make_key(cur->record, k);
        if (strcmp(k, key) == 0) return cur->record;
        cur = cur->next;
    }
    return NULL;
}

void list_traverse(List *list, void (*visit)(StudentRecord *)) {
    ListNode *cur = list->head;
    while (cur) {
        visit(cur->record);
        cur = cur->next;
    }
}