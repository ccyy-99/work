#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl_tree.h"

static int avl_height(AVLNode *node) {
    return node ? node->height : 0;
}

static int avl_max(int a, int b) {
    return a > b ? a : b;
}

static int avl_balance(AVLNode *node) {
    return node ? avl_height(node->left) - avl_height(node->right) : 0;
}

static AVLNode *avl_create_node(Record *data) {
    AVLNode *node = (AVLNode *)malloc(sizeof(AVLNode));
    if (!node) return NULL;
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

static AVLNode *avl_rotate_right(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;
    
    x->right = y;
    y->left = T2;
    
    y->height = avl_max(avl_height(y->left), avl_height(y->right)) + 1;
    x->height = avl_max(avl_height(x->left), avl_height(x->right)) + 1;
    
    return x;
}

static AVLNode *avl_rotate_left(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;
    
    y->left = x;
    x->right = T2;
    
    x->height = avl_max(avl_height(x->left), avl_height(x->right)) + 1;
    y->height = avl_max(avl_height(y->left), avl_height(y->right)) + 1;
    
    return y;
}

static int avl_compare(const Record *a, const Record *b) {
    int cmp = strcmp(a->student_id, b->student_id);
    if (cmp != 0) return cmp;
    return strcmp(a->course_id, b->course_id);
}

static AVLNode *avl_insert_node(AVLNode *node, Record *data) {
    if (!node) return avl_create_node(data);
    
    int cmp = avl_compare(data, node->data);
    if (cmp < 0) {
        node->left = avl_insert_node(node->left, data);
    } else if (cmp > 0) {
        node->right = avl_insert_node(node->right, data);
    } else {
        return node;
    }
    
    node->height = avl_max(avl_height(node->left), avl_height(node->right)) + 1;
    
    int balance = avl_balance(node);
    
    if (balance > 1 && avl_compare(data, node->left->data) < 0) {
        return avl_rotate_right(node);
    }
    
    if (balance < -1 && avl_compare(data, node->right->data) > 0) {
        return avl_rotate_left(node);
    }
    
    if (balance > 1 && avl_compare(data, node->left->data) > 0) {
        node->left = avl_rotate_left(node->left);
        return avl_rotate_right(node);
    }
    
    if (balance < -1 && avl_compare(data, node->right->data) < 0) {
        node->right = avl_rotate_right(node->right);
        return avl_rotate_left(node);
    }
    
    return node;
}

static AVLNode *avl_find_min(AVLNode *node) {
    while (node && node->left) {
        node = node->left;
    }
    return node;
}

static AVLNode *avl_delete_node(AVLNode *node, const char *student_id, const char *course_id) {
    if (!node) return NULL;
    
    int cmp;
    if (strcmp(student_id, node->data->student_id) < 0) {
        cmp = -1;
    } else if (strcmp(student_id, node->data->student_id) > 0) {
        cmp = 1;
    } else {
        cmp = strcmp(course_id, node->data->course_id);
    }
    
    if (cmp < 0) {
        node->left = avl_delete_node(node->left, student_id, course_id);
    } else if (cmp > 0) {
        node->right = avl_delete_node(node->right, student_id, course_id);
    } else {
        if (!node->left || !node->right) {
            AVLNode *temp = node->left ? node->left : node->right;
            if (!temp) {
                destroy_record(node->data);
                free(node);
                return NULL;
            } else {
                destroy_record(node->data);
                node->data = temp->data;
                node->left = temp->left;
                node->right = temp->right;
                node->height = temp->height;
                free(temp);
            }
        } else {
            AVLNode *temp = avl_find_min(node->right);
            Record *old_data = node->data;
            node->data = clone_record(temp->data);
            destroy_record(old_data);
            node->right = avl_delete_node(node->right, temp->data->student_id, temp->data->course_id);
        }
    }
    
    if (!node) return NULL;
    
    node->height = avl_max(avl_height(node->left), avl_height(node->right)) + 1;
    
    int balance = avl_balance(node);
    
    if (balance > 1 && avl_balance(node->left) >= 0) {
        return avl_rotate_right(node);
    }
    
    if (balance > 1 && avl_balance(node->left) < 0) {
        node->left = avl_rotate_left(node->left);
        return avl_rotate_right(node);
    }
    
    if (balance < -1 && avl_balance(node->right) <= 0) {
        return avl_rotate_left(node);
    }
    
    if (balance < -1 && avl_balance(node->right) > 0) {
        node->right = avl_rotate_right(node->right);
        return avl_rotate_left(node);
    }
    
    return node;
}

static void avl_destroy_node(AVLNode *node) {
    if (!node) return;
    avl_destroy_node(node->left);
    avl_destroy_node(node->right);
    destroy_record(node->data);
    free(node);
}

static void avl_to_array_node(AVLNode *node, Record **array, int *index) {
    if (!node) return;
    avl_to_array_node(node->left, array, index);
    array[(*index)++] = node->data;
    avl_to_array_node(node->right, array, index);
}

AVLTree *avl_tree_create(void) {
    AVLTree *tree = (AVLTree *)malloc(sizeof(AVLTree));
    if (!tree) return NULL;
    tree->root = NULL;
    tree->size = 0;
    return tree;
}

void avl_tree_destroy(AVLTree *tree) {
    if (!tree) return;
    avl_tree_clear(tree);
    free(tree);
}

int avl_tree_size(const AVLTree *tree) {
    return tree ? tree->size : 0;
}

void avl_tree_insert(AVLTree *tree, Record *data) {
    if (!tree || !data) return;
    if (avl_tree_find(tree, data->student_id, data->course_id)) {
        return;
    }
    tree->root = avl_insert_node(tree->root, data);
    tree->size++;
}

Record *avl_tree_find(const AVLTree *tree, const char *student_id, const char *course_id) {
    if (!tree || !student_id || !course_id) return NULL;
    
    AVLNode *current = tree->root;
    while (current) {
        int cmp = strcmp(student_id, current->data->student_id);
        if (cmp < 0) {
            current = current->left;
        } else if (cmp > 0) {
            current = current->right;
        } else {
            cmp = strcmp(course_id, current->data->course_id);
            if (cmp == 0) {
                return current->data;
            } else if (cmp < 0) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
    }
    return NULL;
}

int avl_tree_delete(AVLTree *tree, const char *student_id, const char *course_id) {
    if (!tree || !student_id || !course_id) return 0;
    
    if (avl_tree_find(tree, student_id, course_id)) {
        tree->root = avl_delete_node(tree->root, student_id, course_id);
        tree->size--;
        return 1;
    }
    return 0;
}

void avl_tree_clear(AVLTree *tree) {
    if (!tree) return;
    avl_destroy_node(tree->root);
    tree->root = NULL;
    tree->size = 0;
}

Record **avl_tree_to_array(const AVLTree *tree, int *size) {
    if (!tree) {
        if (size) *size = 0;
        return NULL;
    }
    
    int count = avl_tree_size(tree);
    Record **array = (Record **)malloc(count * sizeof(Record *));
    if (!array) {
        if (size) *size = 0;
        return NULL;
    }
    
    int index = 0;
    avl_to_array_node(tree->root, array, &index);
    
    if (size) *size = count;
    return array;
}