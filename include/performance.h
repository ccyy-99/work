#ifndef PERFORMANCE_H
#define PERFORMANCE_H

typedef struct {
    const char *operation;
    const char *data_structure;
    int data_size;
    double time_ms;
    double memory_mb;
} PerformanceResult;

typedef struct {
    PerformanceResult *results;
    int count;
    int capacity;
} PerformanceResults;

void performance_results_init(PerformanceResults *results);

void performance_results_add(PerformanceResults *results, const char *operation,
                             const char *data_structure, int data_size,
                             double time_ms, double memory_mb);

void performance_results_print(const PerformanceResults *results);

void performance_results_export(const PerformanceResults *results, const char *filename);

void performance_results_destroy(PerformanceResults *results);

void run_performance_comparison(int *data_sizes, int size_count);

#endif