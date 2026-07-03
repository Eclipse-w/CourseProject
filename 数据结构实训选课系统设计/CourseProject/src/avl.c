#include "avl.h"
#include <stdlib.h>
#include <stdio.h>

static int height(AVLNode *n) { return n ? n->height : 0; }
static int max_int(int a, int b) { return a > b ? a : b; }

static AVLNode* new_node(StudentRecord *rec) {
    AVLNode *n = (AVLNode*)malloc(sizeof(AVLNode));
    n->record = rec;
    n->left = n->right = NULL;
    n->height = 1;
    return n;
}

static int cmp_key(const char *k1, const char *k2) {
    return strcmp(k1, k2);
}

static AVLNode* right_rotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max_int(height(y->left), height(y->right)) + 1;
    x->height = max_int(height(x->left), height(x->right)) + 1;
    return x;
}

static AVLNode* left_rotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max_int(height(x->left), height(x->right)) + 1;
    y->height = max_int(height(y->left), height(y->right)) + 1;
    return y;
}

static int get_balance(AVLNode *n) {
    return n ? height(n->left) - height(n->right) : 0;
}

AVLNode* avl_create(void) {
    return NULL;
}

AVLNode* avl_insert(AVLNode *root, StudentRecord *rec) {
    if (!root) return new_node(rec);
    char key[64], root_key[64];
    make_key(rec, key);
    make_key(root->record, root_key);
    int cmp = strcmp(key, root_key);
    if (cmp < 0)
        root->left = avl_insert(root->left, rec);
    else if (cmp > 0)
        root->right = avl_insert(root->right, rec);
    else
        return root; // ÖØ¸´£¬²»²åÈë

    root->height = 1 + max_int(height(root->left), height(root->right));
    int balance = get_balance(root);

    if (balance > 1) {
        char left_key[64];
        make_key(rec, key);
        make_key(root->left->record, left_key);
        if (strcmp(key, left_key) < 0)
            return right_rotate(root);
        else {
            root->left = left_rotate(root->left);
            return right_rotate(root);
        }
    }
    if (balance < -1) {
        char right_key[64];
        make_key(rec, key);
        make_key(root->right->record, right_key);
        if (strcmp(key, right_key) > 0)
            return left_rotate(root);
        else {
            root->right = right_rotate(root->right);
            return left_rotate(root);
        }
    }
    return root;
}

static AVLNode* min_value_node(AVLNode *n) {
    AVLNode *cur = n;
    while (cur->left) cur = cur->left;
    return cur;
}

AVLNode* avl_delete(AVLNode *root, const char *id, const char *course_id, int *found) {
    if (!root) { *found = 0; return NULL; }
    char key[64], root_key[64];
    sprintf(key, "%s#%s", id, course_id);
    make_key(root->record, root_key);
    int cmp = strcmp(key, root_key);
    if (cmp < 0)
        root->left = avl_delete(root->left, id, course_id, found);
    else if (cmp > 0)
        root->right = avl_delete(root->right, id, course_id, found);
    else {
        *found = 1;
        if (!root->left) {
            AVLNode *temp = root->right;
            free(root);
            return temp;
        } else if (!root->right) {
            AVLNode *temp = root->left;
            free(root);
            return temp;
        }
        AVLNode *temp = min_value_node(root->right);
        root->record = temp->record;
        root->right = avl_delete(root->right, temp->record->id, temp->record->course_id, found);
    }
    if (!root) return NULL;
    root->height = 1 + max_int(height(root->left), height(root->right));
    int balance = get_balance(root);
    if (balance > 1) {
        if (get_balance(root->left) >= 0)
            return right_rotate(root);
        else {
            root->left = left_rotate(root->left);
            return right_rotate(root);
        }
    }
    if (balance < -1) {
        if (get_balance(root->right) <= 0)
            return left_rotate(root);
        else {
            root->right = right_rotate(root->right);
            return left_rotate(root);
        }
    }
    return root;
}

StudentRecord* avl_search(AVLNode *root, const char *id, const char *course_id) {
    char key[64];
    sprintf(key, "%s#%s", id, course_id);
    while (root) {
        char root_key[64];
        make_key(root->record, root_key);
        int cmp = strcmp(key, root_key);
        if (cmp == 0) return root->record;
        else if (cmp < 0) root = root->left;
        else root = root->right;
    }
    return NULL;
}

void avl_inorder(AVLNode *root, void (*visit)(StudentRecord *)) {
    if (root) {
        avl_inorder(root->left, visit);
        visit(root->record);
        avl_inorder(root->right, visit);
    }
}

int avl_size(AVLNode *root) {
    if (!root) return 0;
    return 1 + avl_size(root->left) + avl_size(root->right);
}

void avl_destroy(AVLNode *root) {
    if (root) {
        avl_destroy(root->left);
        avl_destroy(root->right);
        free(root);
    }
}