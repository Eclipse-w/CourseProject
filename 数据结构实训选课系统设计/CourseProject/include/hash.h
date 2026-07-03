#ifndef HASH_H
#define HASH_H

#include "common.h"

typedef struct HashNode {
    StudentRecord *record;
    struct HashNode *next;
} HashNode;

typedef struct {
    int size;
    HashNode **buckets;
} HashTable;

HashTable* hash_create(int size);
void hash_destroy(HashTable *ht);
void hash_insert(HashTable *ht, StudentRecord *rec);
StudentRecord* hash_search(HashTable *ht, const char *id, const char *course_id);
int hash_delete(HashTable *ht, const char *id, const char *course_id);
void hash_traverse(HashTable *ht, void (*visit)(StudentRecord *));

#endif