#ifndef LIST_H
#define LIST_H

#include "common.h"

typedef struct ListNode {
    StudentRecord *record;
    struct ListNode *prev;
    struct ListNode *next;
} ListNode;

typedef struct {
    ListNode *head;
    ListNode *tail;
    int size;
} List;

void list_init(List *list);
void list_destroy(List *list);
void list_insert(List *list, StudentRecord *rec);
int list_delete(List *list, const char *id, const char *course_id);
StudentRecord* list_search(List *list, const char *id, const char *course_id);
void list_traverse(List *list, void (*visit)(StudentRecord *));

#endif