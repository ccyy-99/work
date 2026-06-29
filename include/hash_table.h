#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "record.h"

typedef struct HashNode {
    Record *data;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode **buckets;
    int capacity;
    int size;
} HashTable;

HashTable *hash_table_create(int capacity);

void hash_table_destroy(HashTable *table);

int hash_table_size(const HashTable *table);

void hash_table_insert(HashTable *table, Record *data);

Record *hash_table_find(const HashTable *table, const char *student_id, const char *course_id);

int hash_table_delete(HashTable *table, const char *student_id, const char *course_id);

void hash_table_clear(HashTable *table);

Record **hash_table_to_array(const HashTable *table, int *size);

#endif