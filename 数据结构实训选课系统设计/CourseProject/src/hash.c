#include "hash.h"
#include <stdlib.h>
#include <string.h>

static unsigned int hash_str(const char *str, int size) {
    unsigned int h = 0;
    while (*str) h = (h << 5) + *str++;
    return h % size;
}

HashTable* hash_create(int size) {
    HashTable *ht = (HashTable*)malloc(sizeof(HashTable));
    ht->size = size;
    ht->buckets = (HashNode**)calloc(size, sizeof(HashNode*));
    return ht;
}

void hash_destroy(HashTable *ht) {
    if (!ht) return;
    for (int i = 0; i < ht->size; i++) {
        HashNode *cur = ht->buckets[i];
        while (cur) {
            HashNode *tmp = cur;
            cur = cur->next;
            free(tmp);
        }
    }
    free(ht->buckets);
    free(ht);
}

void hash_insert(HashTable *ht, StudentRecord *rec) {
    char key[64];
    make_key(rec, key);
    int idx = hash_str(key, ht->size);
    HashNode *new_node = (HashNode*)malloc(sizeof(HashNode));
    new_node->record = rec;
    new_node->next = ht->buckets[idx];
    ht->buckets[idx] = new_node;
}

StudentRecord* hash_search(HashTable *ht, const char *id, const char *course_id) {
    char key[64];
    sprintf(key, "%s#%s", id, course_id);
    int idx = hash_str(key, ht->size);
    HashNode *cur = ht->buckets[idx];
    while (cur) {
        char k[64];
        make_key(cur->record, k);
        if (strcmp(k, key) == 0) return cur->record;
        cur = cur->next;
    }
    return NULL;
}

int hash_delete(HashTable *ht, const char *id, const char *course_id) {
    char key[64];
    sprintf(key, "%s#%s", id, course_id);
    int idx = hash_str(key, ht->size);
    HashNode *cur = ht->buckets[idx], *prev = NULL;
    while (cur) {
        char k[64];
        make_key(cur->record, k);
        if (strcmp(k, key) == 0) {
            if (prev) prev->next = cur->next;
            else ht->buckets[idx] = cur->next;
            free(cur);
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

void hash_traverse(HashTable *ht, void (*visit)(StudentRecord *)) {
    if (!ht) return;
    for (int i = 0; i < ht->size; i++) {
        HashNode *cur = ht->buckets[i];
        while (cur) {
            visit(cur->record);
            cur = cur->next;
        }
    }
}