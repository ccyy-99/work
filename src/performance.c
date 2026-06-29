#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "performance.h"
#include "record.h"
#include "linked_list.h"
#include "avl_tree.h"
#include "hash_table.h"
#include "data_generator.h"

void performance_results_init(PerformanceResults *results) {
    if (!results) return;
    results->results = NULL;
    results->count = 0;
    results->capacity = 0;
}

void performance_results_add(PerformanceResults *results, const char *operation,
                             const char *data_structure, int data_size,
                             double time_ms, double memory_mb) {
    if (!results) return;
    
    if (results->count >= results->capacity) {
        results->capacity = results->capacity == 0 ? 100 : results->capacity * 2;
        results->results = (PerformanceResult *)realloc(results->results,
                            results->capacity * sizeof(PerformanceResult));
        if (!results->results) return;
    }
    
    PerformanceResult *r = &results->results[results->count++];
    strncpy((char *)r->operation, operation, 31);
    strncpy((char *)r->data_structure, data_structure, 31);
    r->data_size = data_size;
    r->time_ms = time_ms;
    r->memory_mb = memory_mb;
}

void performance_results_print(const PerformanceResults *results) {
    if (!results || !results->results || results->count == 0) return;
    
    printf("\nPerformance Results:\n");
    printf("%-20s %-15s %-10s %-12s %-12s\n", "Operation", "Data Structure", "Size", "Time(ms)", "Memory(MB)");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = 0; i < results->count; i++) {
        const PerformanceResult *r = &results->results[i];
        printf("%-20s %-15s %-10d %-12.4f %-12.4f\n",
               r->operation, r->data_structure, r->data_size, r->time_ms, r->memory_mb);
    }
}

void performance_results_export(const PerformanceResults *results, const char *filename) {
    if (!results || !results->results || results->count == 0 || !filename) return;
    
    FILE *fp = fopen(filename, "w");
    if (!fp) return;
    
    fprintf(fp, "Operation,Data Structure,Size,Time(ms),Memory(MB)\n");
    for (int i = 0; i < results->count; i++) {
        const PerformanceResult *r = &results->results[i];
        fprintf(fp, "%s,%s,%d,%.4f,%.4f\n",
                r->operation, r->data_structure, r->data_size, r->time_ms, r->memory_mb);
    }
    
    fclose(fp);
}

void performance_results_destroy(PerformanceResults *results) {
    if (!results) return;
    if (results->results) free(results->results);
    results->results = NULL;
    results->count = 0;
    results->capacity = 0;
}

static LinkedList *generate_test_records(int count) {
    LinkedList *list = linked_list_create();
    if (!list) return NULL;
    
    for (int i = 0; i < count; i++) {
        Record *record = NULL;
        int year_offset = rand() % 4;
        generate_record(&record, i, year_offset);
        if (record) {
            linked_list_insert(list, record);
        }
    }
    
    return list;
}

static double test_linked_list_insert(int count, PerformanceResults *results) {
    LinkedList *list = linked_list_create();
    if (!list) return 0.0;
    
    clock_t start = clock();
    for (int i = 0; i < count; i++) {
        Record *record = NULL;
        int year_offset = rand() % 4;
        generate_record(&record, i, year_offset);
        if (record) {
            linked_list_insert(list, record);
        }
    }
    clock_t end = clock();
    
    double time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    performance_results_add(results, "Insert", "Linked List", count, time_ms, 0.0);
    
    linked_list_destroy(list);
    return time_ms;
}

static double test_linked_list_find(int count, PerformanceResults *results) {
    LinkedList *list = generate_test_records(count);
    if (!list) return 0.0;
    
    int size = linked_list_size(list);
    Record **arr = linked_list_to_array(list, &size);
    
    clock_t start = clock();
    for (int i = 0; i < size && i < 100; i++) {
        Record *r = arr[i];
        linked_list_find(list, r->student_id, r->course_id);
    }
    clock_t end = clock();
    
    double time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    performance_results_add(results, "Find", "Linked List", count, time_ms, 0.0);
    
    free(arr);
    linked_list_destroy(list);
    return time_ms;
}

static double test_linked_list_delete(int count, PerformanceResults *results) {
    LinkedList *list = generate_test_records(count);
    if (!list) return 0.0;
    
    int size = linked_list_size(list);
    Record **arr = linked_list_to_array(list, &size);
    
    clock_t start = clock();
    for (int i = 0; i < size && i < 50; i++) {
        Record *r = arr[i];
        linked_list_delete(list, r->student_id, r->course_id);
    }
    clock_t end = clock();
    
    double time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    performance_results_add(results, "Delete", "Linked List", count, time_ms, 0.0);
    
    free(arr);
    linked_list_destroy(list);
    return time_ms;
}

static double test_avl_tree_insert(int count, PerformanceResults *results) {
    AVLTree *tree = avl_tree_create();
    if (!tree) return 0.0;
    
    clock_t start = clock();
    for (int i = 0; i < count; i++) {
        Record *record = NULL;
        int year_offset = rand() % 4;
        generate_record(&record, i, year_offset);
        if (record) {
            avl_tree_insert(tree, record);
        }
    }
    clock_t end = clock();
    
    double time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    performance_results_add(results, "Insert", "AVL Tree", count, time_ms, 0.0);
    
    avl_tree_destroy(tree);
    return time_ms;
}

static double test_avl_tree_find(int count, PerformanceResults *results) {
    AVLTree *tree = avl_tree_create();
    if (!tree) return 0.0;
    
    int *indices = (int *)malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) indices[i] = i;
    
    for (int i = 0; i < count; i++) {
        int idx = rand() % count;
        int tmp = indices[i];
        indices[i] = indices[idx];
        indices[idx] = tmp;
    }
    
    Record **records = (Record **)malloc(count * sizeof(Record *));
    
    for (int i = 0; i < count; i++) {
        Record *record = NULL;
        int year_offset = rand() % 4;
        generate_record(&record, indices[i], year_offset);
        records[i] = record;
        avl_tree_insert(tree, record);
    }
    
    free(indices);
    
    clock_t start = clock();
    for (int i = 0; i < count && i < 100; i++) {
        Record *r = records[i];
        avl_tree_find(tree, r->student_id, r->course_id);
    }
    clock_t end = clock();
    
    double time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    performance_results_add(results, "Find", "AVL Tree", count, time_ms, 0.0);
    
    for (int i = 0; i < count; i++) {
        if (records[i]) destroy_record(records[i]);
    }
    free(records);
    avl_tree_destroy(tree);
    return time_ms;
}

static double test_avl_tree_delete(int count, PerformanceResults *results) {
    AVLTree *tree = avl_tree_create();
    if (!tree) return 0.0;
    
    int *indices = (int *)malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) indices[i] = i;
    
    for (int i = 0; i < count; i++) {
        int idx = rand() % count;
        int tmp = indices[i];
        indices[i] = indices[idx];
        indices[idx] = tmp;
    }
    
    Record **records = (Record **)malloc(count * sizeof(Record *));
    
    for (int i = 0; i < count; i++) {
        Record *record = NULL;
        int year_offset = rand() % 4;
        generate_record(&record, indices[i], year_offset);
        records[i] = record;
        avl_tree_insert(tree, record);
    }
    
    free(indices);
    
    clock_t start = clock();
    for (int i = 0; i < count && i < 50; i++) {
        Record *r = records[i];
        avl_tree_delete(tree, r->student_id, r->course_id);
    }
    clock_t end = clock();
    
    double time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    performance_results_add(results, "Delete", "AVL Tree", count, time_ms, 0.0);
    
    for (int i = 0; i < count; i++) {
        if (records[i]) destroy_record(records[i]);
    }
    free(records);
    avl_tree_destroy(tree);
    return time_ms;
}

static double test_hash_table_insert(int count, PerformanceResults *results) {
    HashTable *table = hash_table_create(count * 2 + 100);
    if (!table) return 0.0;
    
    clock_t start = clock();
    for (int i = 0; i < count; i++) {
        Record *record = NULL;
        int year_offset = rand() % 4;
        generate_record(&record, i, year_offset);
        if (record) {
            hash_table_insert(table, record);
        }
    }
    clock_t end = clock();
    
    double time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    performance_results_add(results, "Insert", "Hash Table", count, time_ms, 0.0);
    
    hash_table_destroy(table);
    return time_ms;
}

static double test_hash_table_find(int count, PerformanceResults *results) {
    HashTable *table = hash_table_create(count * 2 + 100);
    if (!table) return 0.0;
    
    int *indices = (int *)malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) indices[i] = i;
    
    for (int i = 0; i < count; i++) {
        int idx = rand() % count;
        int tmp = indices[i];
        indices[i] = indices[idx];
        indices[idx] = tmp;
    }
    
    Record **records = (Record **)malloc(count * sizeof(Record *));
    
    for (int i = 0; i < count; i++) {
        Record *record = NULL;
        int year_offset = rand() % 4;
        generate_record(&record, indices[i], year_offset);
        records[i] = record;
        hash_table_insert(table, record);
    }
    
    free(indices);
    
    clock_t start = clock();
    for (int i = 0; i < count && i < 100; i++) {
        Record *r = records[i];
        hash_table_find(table, r->student_id, r->course_id);
    }
    clock_t end = clock();
    
    double time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    performance_results_add(results, "Find", "Hash Table", count, time_ms, 0.0);
    
    for (int i = 0; i < count; i++) {
        if (records[i]) destroy_record(records[i]);
    }
    free(records);
    hash_table_destroy(table);
    return time_ms;
}

static double test_hash_table_delete(int count, PerformanceResults *results) {
    HashTable *table = hash_table_create(count * 2 + 100);
    if (!table) return 0.0;
    
    int *indices = (int *)malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) indices[i] = i;
    
    for (int i = 0; i < count; i++) {
        int idx = rand() % count;
        int tmp = indices[i];
        indices[i] = indices[idx];
        indices[idx] = tmp;
    }
    
    Record **records = (Record **)malloc(count * sizeof(Record *));
    
    for (int i = 0; i < count; i++) {
        Record *record = NULL;
        int year_offset = rand() % 4;
        generate_record(&record, indices[i], year_offset);
        records[i] = record;
        hash_table_insert(table, record);
    }
    
    free(indices);
    
    clock_t start = clock();
    for (int i = 0; i < count && i < 50; i++) {
        Record *r = records[i];
        hash_table_delete(table, r->student_id, r->course_id);
    }
    clock_t end = clock();
    
    double time_ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    performance_results_add(results, "Delete", "Hash Table", count, time_ms, 0.0);
    
    for (int i = 0; i < count; i++) {
        if (records[i]) destroy_record(records[i]);
    }
    free(records);
    hash_table_destroy(table);
    return time_ms;
}

void run_performance_comparison(int *data_sizes, int size_count) {
    PerformanceResults results;
    performance_results_init(&results);
    
    data_generator_srand();
    
    for (int i = 0; i < size_count; i++) {
        int count = data_sizes[i];
        printf("Testing %d records...\n", count);
        
        test_linked_list_insert(count, &results);
        test_linked_list_find(count, &results);
        test_linked_list_delete(count, &results);
        
        test_avl_tree_insert(count, &results);
        test_avl_tree_find(count, &results);
        test_avl_tree_delete(count, &results);
        
        test_hash_table_insert(count, &results);
        test_hash_table_find(count, &results);
        test_hash_table_delete(count, &results);
    }
    
    performance_results_print(&results);
    performance_results_export(&results, "data/performance_report.csv");
    
    FILE *fp = fopen("data/complexity_report.txt", "w");
    if (fp) {
        fprintf(fp, "Complexity Analysis Report\n");
        fprintf(fp, "=========================\n\n");
        fprintf(fp, "Time Complexity Analysis:\n");
        fprintf(fp, "------------------------\n");
        fprintf(fp, "Data Structure | Insert | Find | Delete | Sort\n");
        fprintf(fp, "---------------|--------|------|--------|------\n");
        fprintf(fp, "Linked List    | O(1)   | O(n) | O(n)   | O(n log n)\n");
        fprintf(fp, "AVL Tree       | O(log n) | O(log n) | O(log n) | O(n)\n");
        fprintf(fp, "Hash Table     | O(1)   | O(1) | O(1)   | O(n log n)\n");
        fprintf(fp, "\nAnalysis:\n");
        fprintf(fp, "1. Linked List is suitable for frequent insertions but slow lookups\n");
        fprintf(fp, "2. AVL Tree is suitable for ordered traversal and frequent lookups\n");
        fprintf(fp, "3. Hash Table is suitable for frequent insertions and lookups\n");
        fclose(fp);
    }
    
    performance_results_destroy(&results);
}