#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "record.h"

typedef struct Node {
    Record *data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int size;
} LinkedList;

LinkedList *linked_list_create(void);

void linked_list_destroy(LinkedList *list);

int linked_list_size(const LinkedList *list);

void linked_list_insert(LinkedList *list, Record *data);

Record *linked_list_find(const LinkedList *list, const char *student_id, const char *course_id);

Record *linked_list_find_by_student_id(const LinkedList *list, const char *student_id);

LinkedList *linked_list_find_by_course_name(const LinkedList *list, const char *course_name);

LinkedList *linked_list_find_by_name(const LinkedList *list, const char *name);

int linked_list_delete(LinkedList *list, const char *student_id, const char *course_id);

void linked_list_clear(LinkedList *list);

Record **linked_list_to_array(const LinkedList *list, int *size);

int linked_list_import_from_csv(LinkedList **list, const char *filename);

int linked_list_export_to_csv(const LinkedList *list, const char *filename);

#endif