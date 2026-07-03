#ifndef AVL_H
#define AVL_H

#include "common.h"

typedef struct AVLNode {
    StudentRecord *record;
    struct AVLNode *left;
    struct AVLNode *right;
    int height;
} AVLNode;

AVLNode* avl_create(void);
void avl_destroy(AVLNode *root);
AVLNode* avl_insert(AVLNode *root, StudentRecord *rec);
AVLNode* avl_delete(AVLNode *root, const char *id, const char *course_id, int *found);
StudentRecord* avl_search(AVLNode *root, const char *id, const char *course_id);
void avl_inorder(AVLNode *root, void (*visit)(StudentRecord *));
int avl_size(AVLNode *root);

#endif