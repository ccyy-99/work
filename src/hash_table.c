#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash_table.h"

static unsigned int hash_function(const char *student_id, const char *course_id, int capacity) {
    unsigned int hash = 5381;
    int c;
    
    while ((c = *student_id++)) {
        hash = ((hash << 5) + hash) + c;
    }
    while ((c = *course_id++)) {
        hash = ((hash << 5) + hash) + c;
    }
    
    return hash % capacity;
}

HashTable *hash_table_create(int capacity) {
    if (capacity <= 0) capacity = 100;
    
    HashTable *table = (HashTable *)malloc(sizeof(HashTable));
    if (!table) return NULL;
    
    table->buckets = (HashNode **)calloc(capacity, sizeof(HashNode *));
    if (!table->buckets) {
        free(table);
        return NULL;
    }
    
    table->capacity = capacity;
    table->size = 0;
    
    return table;
}

void hash_table_destroy(HashTable *table) {
    if (!table) return;
    hash_table_clear(table);
    free(table->buckets);
    free(table);
}

int hash_table_size(const HashTable *table) {
    return table ? table->size : 0;
}

void hash_table_insert(HashTable *table, Record *data) {
    if (!table || !data) return;
    
    unsigned int index = hash_function(data->student_id, data->course_id, table->capacity);
    
    HashNode *node = (HashNode *)malloc(sizeof(HashNode));
    if (!node) return;
    
    node->data = data;
    node->next = table->buckets[index];
    table->buckets[index] = node;
    
    table->size++;
}

Record *hash_table_find(const HashTable *table, const char *student_id, const char *course_id) {
    if (!table || !student_id || !course_id) return NULL;
    
    unsigned int index = hash_function(student_id, course_id, table->capacity);
    
    HashNode *current = table->buckets[index];
    while (current) {
        if (strcmp(current->data->student_id, student_id) == 0 &&
            strcmp(current->data->course_id, course_id) == 0) {
            return current->data;
        }
        current = current->next;
    }
    
    return NULL;
}

int hash_table_delete(HashTable *table, const char *student_id, const char *course_id) {
    if (!table || !student_id || !course_id) return 0;
    
    unsigned int index = hash_function(student_id, course_id, table->capacity);
    
    HashNode *current = table->buckets[index];
    HashNode *prev = NULL;
    
    while (current) {
        if (strcmp(current->data->student_id, student_id) == 0 &&
            strcmp(current->data->course_id, course_id) == 0) {
            if (prev) {
                prev->next = current->next;
            } else {
                table->buckets[index] = current->next;
            }
            destroy_record(current->data);
            free(current);
            table->size--;
            return 1;
        }
        prev = current;
        current = current->next;
    }
    
    return 0;
}

void hash_table_clear(HashTable *table) {
    if (!table) return;
    
    for (int i = 0; i < table->capacity; i++) {
        HashNode *current = table->buckets[i];
        while (current) {
            HashNode *next = current->next;
            destroy_record(current->data);
            free(current);
            current = next;
        }
        table->buckets[i] = NULL;
    }
    table->size = 0;
}

Record **hash_table_to_array(const HashTable *table, int *size) {
    if (!table) {
        if (size) *size = 0;
        return NULL;
    }
    
    Record **array = (Record **)malloc(table->size * sizeof(Record *));
    if (!array) {
        if (size) *size = 0;
        return NULL;
    }
    
    int index = 0;
    for (int i = 0; i < table->capacity; i++) {
        HashNode *current = table->buckets[i];
        while (current) {
            array[index++] = current->data;
            current = current->next;
        }
    }
    
    if (size) *size = table->size;
    return array;
}
