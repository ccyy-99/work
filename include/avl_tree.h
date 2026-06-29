#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "record.h"

typedef struct AVLNode {
    Record *data;
    struct AVLNode *left;
    struct AVLNode *right;
    int height;
} AVLNode;

typedef struct {
    AVLNode *root;
    int size;
} AVLTree;

AVLTree *avl_tree_create(void);

void avl_tree_destroy(AVLTree *tree);

int avl_tree_size(const AVLTree *tree);

void avl_tree_insert(AVLTree *tree, Record *data);

Record *avl_tree_find(const AVLTree *tree, const char *student_id, const char *course_id);

int avl_tree_delete(AVLTree *tree, const char *student_id, const char *course_id);

void avl_tree_clear(AVLTree *tree);

Record **avl_tree_to_array(const AVLTree *tree, int *size);

#endif