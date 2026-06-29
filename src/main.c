#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "record.h"
#include "linked_list.h"
#include "avl_tree.h"
#include "hash_table.h"
#include "query.h"
#include "statistics.h"
#include "data_generator.h"
#include "performance.h"

static LinkedList *g_list = NULL;
static AVLTree *g_avl_tree = NULL;
static HashTable *g_hash_table = NULL;

void print_menu(void);
int input_string(char *buffer, int max_len, const char *prompt);
int input_int(const char *prompt);
float input_float(const char *prompt);
char input_char(const char *prompt);

void load_data(void);
void save_data(void);
void generate_test_data_menu(void);

void handle_insert(void);
void handle_delete(void);
void handle_update(void);
void handle_find(void);
void handle_query(void);
void handle_statistics(void);
void handle_cleanup_expired(void);
void handle_sort(void);
void handle_performance_test(void);
void sync_all_structures(void);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    printf("===========================================\n");
    printf("   校园选课记录检索与大数据分析系统\n");
    printf("===========================================\n\n");
    
    data_generator_srand();
    
    int choice;
    do {
        print_menu();
        printf("请选择功能 (0-13): ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        }
        while (getchar() != '\n');
        
        switch (choice) {
            case 1: load_data(); break;
            case 2: save_data(); break;
            case 3: generate_test_data_menu(); break;
            case 4: handle_insert(); break;
            case 5: handle_delete(); break;
            case 6: handle_update(); break;
            case 7: handle_find(); break;
            case 8: handle_query(); break;
            case 9: handle_statistics(); break;
            case 10: handle_cleanup_expired(); break;
            case 11: handle_sort(); break;
            case 12: handle_performance_test(); break;
            case 13: sync_all_structures(); break;
            case 0: printf("感谢使用，再见！\n"); break;
            default: printf("无效选择，请重新输入。\n");
        }
        
        if (choice != 0) {
            printf("\n按回车键继续...");
            while (getchar() != '\n');
        }
        
    } while (choice != 0);
    
    if (g_list) linked_list_destroy(g_list);
    if (g_avl_tree) avl_tree_destroy(g_avl_tree);
    if (g_hash_table) hash_table_destroy(g_hash_table);
    
    return 0;
}

void print_menu(void) {
    printf("\n========== 主菜单 ==========\n");
    printf("  1. 从文件加载数据\n");
    printf("  2. 保存数据到文件\n");
    printf("  3. 生成测试数据\n");
    printf("  4. 插入选课记录\n");
    printf("  5. 删除选课记录\n");
    printf("  6. 修改选课记录\n");
    printf("  7. 查找选课记录\n");
    printf("  8. 多条件筛选与排序\n");
    printf("  9. 数据统计分析\n");
    printf(" 10. 清理过期记录\n");
    printf(" 11. 排序显示\n");
    printf(" 12. 性能测试\n");
    printf(" 13. 同步所有数据结构\n");
    printf("  0. 退出系统\n");
    printf("============================\n");
}

int input_string(char *buffer, int max_len, const char *prompt) {
    printf("%s", prompt);
    if (fgets(buffer, max_len, stdin)) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        return 1;
    }
    return 0;
}

int input_int(const char *prompt) {
    printf("%s", prompt);
    int value;
    if (scanf("%d", &value) != 1) {
        while (getchar() != '\n');
        return -1;
    }
    while (getchar() != '\n');
    return value;
}

float input_float(const char *prompt) {
    printf("%s", prompt);
    float value;
    if (scanf("%f", &value) != 1) {
        while (getchar() != '\n');
        return -1;
    }
    while (getchar() != '\n');
    return value;
}

char input_char(const char *prompt) {
    printf("%s", prompt);
    char value = getchar();
    while (getchar() != '\n');
    return value;
}

void load_data(void) {
    char filename[256];
    input_string(filename, sizeof(filename), "请输入文件名: ");
    
    int count = linked_list_import_from_csv(&g_list, filename);
    if (count >= 0) {
        if (g_avl_tree) avl_tree_destroy(g_avl_tree);
        if (g_hash_table) hash_table_destroy(g_hash_table);
        
        g_avl_tree = avl_tree_create();
        g_hash_table = hash_table_create(count * 2 + 100);
        
        Node *current = g_list->head;
        while (current) {
            avl_tree_insert(g_avl_tree, clone_record(current->data));
            hash_table_insert(g_hash_table, clone_record(current->data));
            current = current->next;
        }
        
        printf("成功加载 %d 条记录！\n", count);
    } else {
        printf("加载失败！\n");
    }
}

void save_data(void) {
    if (!g_list || linked_list_size(g_list) == 0) {
        printf("没有数据可保存！\n");
        return;
    }
    
    char filename[256];
    input_string(filename, sizeof(filename), "请输入保存文件名: ");
    
    int count = linked_list_export_to_csv(g_list, filename);
    if (count >= 0) {
        printf("成功保存 %d 条记录到 %s\n", count, filename);
    } else {
        printf("保存失败！\n");
    }
}

void generate_test_data_menu(void) {
    int count = input_int("请输入要生成的记录数量 (100/1000/10000): ");
    
    if (g_list) linked_list_destroy(g_list);
    if (g_avl_tree) avl_tree_destroy(g_avl_tree);
    if (g_hash_table) hash_table_destroy(g_hash_table);
    
    printf("正在生成 %d 条测试数据...\n", count);
    
    g_list = generate_test_data_performance(count);
    g_avl_tree = avl_tree_create();
    g_hash_table = hash_table_create(count * 2 + 100);
    
    Node *current = g_list->head;
    while (current) {
        avl_tree_insert(g_avl_tree, clone_record(current->data));
        hash_table_insert(g_hash_table, clone_record(current->data));
        current = current->next;
    }
    
    printf("成功生成 %d 条测试数据！\n", linked_list_size(g_list));
}

void handle_insert(void) {
    if (!g_list) {
        printf("请先生成或加载数据！\n");
        return;
    }
    
    char student_id[STUDENT_ID_LEN];
    char name[NAME_LEN];
    char college[COLLEGE_LEN];
    char course_id[COURSE_ID_LEN];
    char course_name[COURSE_NAME_LEN];
    float credit;
    char semester[SEMESTER_LEN];
    char selection_date[DATE_LEN];
    int score;
    
    printf("\n========== 插入选课记录 ==========\n");
    input_string(student_id, sizeof(student_id), "学号 (12位): ");
    input_string(name, sizeof(name), "姓名: ");
    input_string(college, sizeof(college), "学院: ");
    input_string(course_id, sizeof(course_id), "课程编号 (8位): ");
    input_string(course_name, sizeof(course_name), "课程名称: ");
    credit = input_float("学分: ");
    input_string(semester, sizeof(semester), "选课学期 (YYYY-01/02): ");
    input_string(selection_date, sizeof(selection_date), "选课日期 (YYYY-MM-DD): ");
    score = input_int("成绩 (0-100, -1表示未评分): ");
    
    Record *record = create_record(student_id, name, college, course_id,
                                   course_name, credit, semester, selection_date, score);
    if (!record) {
        printf("创建记录失败！\n");
        return;
    }
    
    linked_list_insert(g_list, record);
    avl_tree_insert(g_avl_tree, clone_record(record));
    hash_table_insert(g_hash_table, clone_record(record));
    
    printf("插入成功！\n");
}

void handle_delete(void) {
    if (!g_list) {
        printf("请先生成或加载数据！\n");
        return;
    }
    
    char student_id[STUDENT_ID_LEN];
    char course_id[COURSE_ID_LEN];
    
    printf("\n========== 删除选课记录 ==========\n");
    input_string(student_id, sizeof(student_id), "学号: ");
    input_string(course_id, sizeof(course_id), "课程编号: ");
    
    int deleted = 0;
    
    if (linked_list_find(g_list, student_id, course_id)) {
        linked_list_delete(g_list, student_id, course_id);
        deleted++;
    }
    
    if (avl_tree_find(g_avl_tree, student_id, course_id)) {
        avl_tree_delete(g_avl_tree, student_id, course_id);
        deleted++;
    }
    
    if (hash_table_find(g_hash_table, student_id, course_id)) {
        hash_table_delete(g_hash_table, student_id, course_id);
        deleted++;
    }
    
    if (deleted > 0) {
        printf("删除成功！\n");
    } else {
        printf("未找到要删除的记录！\n");
    }
}

void handle_update(void) {
    if (!g_list) {
        printf("请先生成或加载数据！\n");
        return;
    }
    
    char student_id[STUDENT_ID_LEN];
    char course_id[COURSE_ID_LEN];
    char field[32];
    
    printf("\n========== 修改选课记录 ==========\n");
    input_string(student_id, sizeof(student_id), "学号: ");
    input_string(course_id, sizeof(course_id), "课程编号: ");
    
    printf("可修改字段: score, selection_date\n");
    input_string(field, sizeof(field), "要修改的字段: ");
    
    Record *record = linked_list_find(g_list, student_id, course_id);
    
    if (!record) {
        printf("未找到记录！\n");
        return;
    }
    
    if (strcmp(field, "score") == 0) {
        int new_score = input_int("新成绩: ");
        record->score = new_score;
        printf("成绩已更新！\n");
    } else if (strcmp(field, "selection_date") == 0) {
        char new_date[DATE_LEN];
        input_string(new_date, sizeof(new_date), "新选课日期 (YYYY-MM-DD): ");
        strncpy(record->selection_date, new_date, DATE_LEN - 1);
        printf("选课日期已更新！\n");
    } else {
        printf("不支持修改该字段！\n");
    }
}

void handle_find(void) {
    if (!g_list) {
        printf("请先生成或加载数据！\n");
        return;
    }
    
    int choice = input_int("\n========== 查找选课记录 ==========\n1. 按学号+课程编号查找\n2. 按学号查找\n3. 按课程名称模糊查找\n4. 按姓名模糊查找\n选择: ");
    
    Record *record = NULL;
    LinkedList *results = NULL;
    char input[128];
    
    switch (choice) {
        case 1: {
            char student_id[STUDENT_ID_LEN];
            char course_id[COURSE_ID_LEN];
            input_string(student_id, sizeof(student_id), "学号: ");
            input_string(course_id, sizeof(course_id), "课程编号: ");
            record = linked_list_find(g_list, student_id, course_id);
            break;
        }
        case 2: {
            char student_id[STUDENT_ID_LEN];
            input_string(student_id, sizeof(student_id), "学号: ");
            record = linked_list_find_by_student_id(g_list, student_id);
            break;
        }
        case 3: {
            input_string(input, sizeof(input), "课程名称(模糊): ");
            results = linked_list_find_by_course_name(g_list, input);
            break;
        }
        case 4: {
            input_string(input, sizeof(input), "姓名(模糊): ");
            results = linked_list_find_by_name(g_list, input);
            break;
        }
        default:
            printf("无效选择！\n");
            return;
    }
    
    if (record) {
        print_record_header();
        print_record(record);
    } else if (results && linked_list_size(results) > 0) {
        printf("\n找到 %d 条记录:\n", linked_list_size(results));
        print_record_header();
        Node *current = results->head;
        while (current) {
            print_record(current->data);
            current = current->next;
        }
        linked_list_destroy(results);
    } else {
        printf("未找到记录！\n");
    }
}

void handle_query(void) {
    if (!g_list) {
        printf("请先生成或加载数据！\n");
        return;
    }
    
    printf("\n========== 多条件筛选与排序 ==========\n");
    
    FilterCriteria filter;
    memset(&filter, 0, sizeof(FilterCriteria));
    
    char input[128];
    printf("课程名称 (直接回车跳过): ");
    if (fgets(input, sizeof(input), stdin) && strlen(input) > 1) {
        input[strcspn(input, "\r\n")] = '\0';
        strncpy(filter.course_name, input, COURSE_NAME_LEN - 1);
    }
    
    printf("选课学期 (YYYY-01/02, 直接回车跳过): ");
    if (fgets(input, sizeof(input), stdin) && strlen(input) > 1) {
        input[strcspn(input, "\r\n")] = '\0';
        strncpy(filter.semester, input, SEMESTER_LEN - 1);
    }
    
    printf("成绩下限 (直接回车跳过): ");
    if (fgets(input, sizeof(input), stdin) && strlen(input) > 1) {
        filter.score_min = atoi(input);
        filter.score_min_set = 1;
    }
    
    printf("成绩上限 (直接回车跳过): ");
    if (fgets(input, sizeof(input), stdin) && strlen(input) > 1) {
        filter.score_max = atoi(input);
        filter.score_max_set = 1;
    }
    
    printf("学院 (直接回车跳过): ");
    if (fgets(input, sizeof(input), stdin) && strlen(input) > 1) {
        input[strcspn(input, "\r\n")] = '\0';
        strncpy(filter.college, input, COLLEGE_LEN - 1);
    }
    
    LinkedList *filtered = filter_linked_list(g_list, &filter);
    
    if (!filtered || linked_list_size(filtered) == 0) {
        printf("\n没有符合条件的数据！\n");
        if (filtered) linked_list_destroy(filtered);
        return;
    }
    
    printf("\n筛选出 %d 条记录\n", linked_list_size(filtered));
    
    SortCriteria criteria[3];
    int criteria_count = 0;
    
    printf("\n排序方式:\n");
    printf("1. 按成绩升序\n2. 按成绩降序\n3. 按学号升序\n4. 按学号降序\n");
    printf("5. 先成绩降序，再学号升序\n6. 先学号升序，再成绩降序\n");
    
    int sort_choice = input_int("选择排序方式: ");
    
    switch (sort_choice) {
        case 1: criteria[0] = (SortCriteria){"score", 1}; criteria_count = 1; break;
        case 2: criteria[0] = (SortCriteria){"score", 0}; criteria_count = 1; break;
        case 3: criteria[0] = (SortCriteria){"student_id", 1}; criteria_count = 1; break;
        case 4: criteria[0] = (SortCriteria){"student_id", 0}; criteria_count = 1; break;
        case 5: criteria[0] = (SortCriteria){"score", 0}; criteria[1] = (SortCriteria){"student_id", 1}; criteria_count = 2; break;
        case 6: criteria[0] = (SortCriteria){"student_id", 1}; criteria[1] = (SortCriteria){"score", 0}; criteria_count = 2; break;
        default: criteria[0] = (SortCriteria){"score", 0}; criteria_count = 1;
    }
    
    LinkedList *sorted = sort_linked_list(filtered, criteria, criteria_count);
    
    int page = 1;
    int page_size = 20;
    int total_pages = (linked_list_size(sorted) + page_size - 1) / page_size;
    
    while (page > 0 && page <= total_pages) {
        print_record_header();
        Node *current = sorted->head;
        int count = 0;
        int start = (page - 1) * page_size;
        
        while (current) {
            if (count >= start && count < start + page_size) {
                print_record(current->data);
            }
            current = current->next;
            count++;
        }
        
        printf("\n第 %d/%d 页\n", page, total_pages);
        printf("输入页码 (0退出, -1导出到CSV): ");
        scanf("%d", &page);
        while (getchar() != '\n');
        
        if (page == -1) {
            char filename[256];
            printf("导出文件名: ");
            scanf("%s", filename);
            while (getchar() != '\n');
            
            FILE *fp = fopen(filename, "w");
            if (fp) {
                fprintf(fp, "学号,姓名,学院,课程编号,课程名称,学分,选课学期,选课日期,成绩\n");
                Node *r = sorted->head;
                while (r) {
                    print_record_line(r->data, fp);
                    r = r->next;
                }
                fclose(fp);
                printf("已导出到 %s\n", filename);
            }
            break;
        }
    }
    
    linked_list_destroy(filtered);
    linked_list_destroy(sorted);
}

void handle_statistics(void) {
    if (!g_list || linked_list_size(g_list) == 0) {
        printf("没有数据可统计！\n");
        return;
    }
    
    printf("\n========== 数据统计分析 ==========\n");
    printf("1. 课程选课统计\n");
    printf("2. 学生选课统计\n");
    printf("3. 学院选课统计\n");
    printf("4. 学期选课统计\n");
    printf("5. 成绩分布统计\n");
    printf("6. 综合统计报告\n");
    
    int choice = input_int("选择: ");
    
    int size;
    Record **array = linked_list_to_array(g_list, &size);
    if (!array) return;
    
    switch (choice) {
        case 1: {
            CourseStatistics *stats = statistics_by_course((const Record**)array, size, &size);
            if (stats) {
                statistics_print_courses(stats, size);
                free(stats);
            }
            break;
        }
        case 2: {
            StudentStatistics *stats = statistics_by_student((const Record**)array, size, &size);
            if (stats) {
                statistics_print_students(stats, size > 10 ? 10 : size);
                free(stats);
            }
            break;
        }
        case 3: {
            CollegeStatistics *stats = statistics_by_college((const Record**)array, size, &size);
            if (stats) {
                statistics_print_colleges(stats, size);
                free(stats);
            }
            break;
        }
        case 4: {
            SemesterStatistics *stats = statistics_by_semester((const Record**)array, size, &size);
            if (stats) {
                statistics_print_semesters(stats, size);
                free(stats);
            }
            break;
        }
        case 5: {
            ScoreDistribution dist = statistics_score_distribution((const Record**)array, size);
            statistics_print_score_distribution(&dist);
            break;
        }
        case 6: {
            StatisticsResult *result = statistics_all((const Record**)array, size, NULL, 0);
            if (result) {
                statistics_print(result);
                statistics_destroy(result);
            }
            break;
        }
        default:
            printf("无效选择！\n");
    }
    
    free(array);
}

void handle_cleanup_expired(void) {
    if (!g_list || linked_list_size(g_list) == 0) {
        printf("没有数据！\n");
        return;
    }
    
    const char *expired_before = "2023-09-01";
    
    int expired_count = 0;
    Node *current = g_list->head;
    while (current) {
        if (date_compare(current->data->selection_date, expired_before) < 0) {
            expired_count++;
        }
        current = current->next;
    }
    
    if (expired_count == 0) {
        printf("没有过期记录（选课日期早于 %s）\n", expired_before);
        return;
    }
    
    printf("\n找到 %d 条过期记录（选课日期早于 %s）\n", expired_count, expired_before);
    
    char confirm = input_char("确认删除这些记录？(y/n): ");
    if (confirm != 'y' && confirm != 'Y') {
        printf("取消删除。\n");
        return;
    }
    
    current = g_list->head;
    while (current) {
        if (date_compare(current->data->selection_date, expired_before) < 0) {
            avl_tree_delete(g_avl_tree, current->data->student_id, current->data->course_id);
            hash_table_delete(g_hash_table, current->data->student_id, current->data->course_id);
        }
        current = current->next;
    }
    
    LinkedList *new_list = linked_list_create();
    current = g_list->head;
    while (current) {
        if (date_compare(current->data->selection_date, expired_before) >= 0) {
            linked_list_insert(new_list, current->data);
        } else {
            destroy_record(current->data);
        }
        Node *next = current->next;
        free(current);
        current = next;
    }
    
    g_list->head = new_list->head;
    g_list->tail = new_list->tail;
    g_list->size = new_list->size;
    free(new_list);
    
    printf("已删除 %d 条过期记录！\n", expired_count);
}

void handle_sort(void) {
    if (!g_list || linked_list_size(g_list) == 0) {
        printf("没有数据！\n");
        return;
    }
    
    printf("\n========== 排序显示 ==========\n");
    printf("1. 按成绩升序\n");
    printf("2. 按成绩降序\n");
    printf("3. 按学号升序\n");
    printf("4. 按学号降序\n");
    printf("5. 按选课日期升序\n");
    printf("6. 按选课日期降序\n");
    
    int choice = input_int("选择排序方式: ");
    
    int size;
    Record **array = linked_list_to_array(g_list, &size);
    if (!array) return;
    
    int (*compare_func)(const void*, const void*);
    
    switch (choice) {
        case 1: compare_func = compare_by_score; break;
        case 2: compare_func = compare_by_score; break;
        case 3: compare_func = compare_by_student_id; break;
        case 4: compare_func = compare_by_student_id; break;
        case 5: compare_func = compare_by_selection_date; break;
        case 6: compare_func = compare_by_selection_date; break;
        default: compare_func = compare_by_score;
    }
    
    qsort(array, size, sizeof(Record*), compare_func);
    
    LinkedList *sorted = linked_list_create();
    if (choice == 2 || choice == 4 || choice == 6) {
        for (int i = size - 1; i >= 0; i--) {
            linked_list_insert(sorted, clone_record(array[i]));
        }
    } else {
        for (int i = 0; i < size; i++) {
            linked_list_insert(sorted, clone_record(array[i]));
        }
    }
    
    free(array);
    
    int page = 1;
    int page_size = 20;
    int total_pages = (linked_list_size(sorted) + page_size - 1) / page_size;
    
    while (page > 0 && page <= total_pages) {
        print_record_header();
        Node *current = sorted->head;
        int count = 0;
        int start = (page - 1) * page_size;
        
        while (current) {
            if (count >= start && count < start + page_size) {
                print_record(current->data);
            }
            current = current->next;
            count++;
        }
        
        printf("\n第 %d/%d 页\n", page, total_pages);
        printf("输入页码 (0退出): ");
        scanf("%d", &page);
        while (getchar() != '\n');
    }
    
    linked_list_destroy(sorted);
}

void handle_performance_test(void) {
    printf("\n========== 性能测试 ==========\n");
    printf("正在进行性能对比测试，请稍候...\n");
    
    data_generator_srand();
    
    int data_sizes[] = {100, 1000, 10000};
    
    for (int idx = 0; idx < 3; idx++) {
        int count = data_sizes[idx];
        printf("\n--- Testing %d records ---\n", count);
        
        LinkedList *list = linked_list_create();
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
        double ll_insert = (double)(end - start) / CLOCKS_PER_SEC * 1000;
        printf("Linked List Insert: %.4f ms\n", ll_insert);
        
        int size;
        Record **arr = linked_list_to_array(list, &size);
        
        start = clock();
        for (int i = 0; i < size && i < 100; i++) {
            linked_list_find(list, arr[i]->student_id, arr[i]->course_id);
        }
        end = clock();
        double ll_find = (double)(end - start) / CLOCKS_PER_SEC * 1000;
        printf("Linked List Find: %.4f ms\n", ll_find);
        
        start = clock();
        for (int i = 0; i < size && i < 50; i++) {
            linked_list_delete(list, arr[i]->student_id, arr[i]->course_id);
        }
        end = clock();
        double ll_delete = (double)(end - start) / CLOCKS_PER_SEC * 1000;
        printf("Linked List Delete: %.4f ms\n", ll_delete);
        
        free(arr);
        linked_list_destroy(list);
        
        AVLTree *tree = avl_tree_create();
        start = clock();
        for (int i = 0; i < count; i++) {
            Record *record = NULL;
            int year_offset = rand() % 4;
            generate_record(&record, i, year_offset);
            if (record) {
                avl_tree_insert(tree, record);
            }
        }
        end = clock();
        double avl_insert = (double)(end - start) / CLOCKS_PER_SEC * 1000;
        printf("AVL Tree Insert: %.4f ms\n", avl_insert);
        
        int tree_size;
        Record **tree_arr = avl_tree_to_array(tree, &tree_size);
        
        start = clock();
        for (int i = 0; i < tree_size && i < 100; i++) {
            avl_tree_find(tree, tree_arr[i]->student_id, tree_arr[i]->course_id);
        }
        end = clock();
        double avl_find = (double)(end - start) / CLOCKS_PER_SEC * 1000;
        printf("AVL Tree Find: %.4f ms\n", avl_find);
        
        start = clock();
        for (int i = 0; i < tree_size && i < 50; i++) {
            avl_tree_delete(tree, tree_arr[i]->student_id, tree_arr[i]->course_id);
        }
        end = clock();
        double avl_delete = (double)(end - start) / CLOCKS_PER_SEC * 1000;
        printf("AVL Tree Delete: %.4f ms\n", avl_delete);
        
        free(tree_arr);
        avl_tree_destroy(tree);
        
        HashTable *ht = hash_table_create(count * 2 + 100);
        start = clock();
        for (int i = 0; i < count; i++) {
            Record *record = NULL;
            int year_offset = rand() % 4;
            generate_record(&record, i, year_offset);
            if (record) {
                hash_table_insert(ht, record);
            }
        }
        end = clock();
        double ht_insert = (double)(end - start) / CLOCKS_PER_SEC * 1000;
        printf("Hash Table Insert: %.4f ms\n", ht_insert);
        
        int ht_size;
        Record **ht_arr = hash_table_to_array(ht, &ht_size);
        
        start = clock();
        for (int i = 0; i < ht_size && i < 100; i++) {
            hash_table_find(ht, ht_arr[i]->student_id, ht_arr[i]->course_id);
        }
        end = clock();
        double ht_find = (double)(end - start) / CLOCKS_PER_SEC * 1000;
        printf("Hash Table Find: %.4f ms\n", ht_find);
        
        start = clock();
        for (int i = 0; i < ht_size && i < 50; i++) {
            hash_table_delete(ht, ht_arr[i]->student_id, ht_arr[i]->course_id);
        }
        end = clock();
        double ht_delete = (double)(end - start) / CLOCKS_PER_SEC * 1000;
        printf("Hash Table Delete: %.4f ms\n", ht_delete);
        
        free(ht_arr);
        hash_table_destroy(ht);
    }
    
    printf("\n性能测试完成！\n");
}

void sync_all_structures(void) {
    if (!g_list) {
        printf("链表为空！\n");
        return;
    }
    
    printf("\n========== 同步所有数据结构 ==========\n");
    
    if (g_avl_tree) avl_tree_destroy(g_avl_tree);
    if (g_hash_table) hash_table_destroy(g_hash_table);
    
    g_avl_tree = avl_tree_create();
    g_hash_table = hash_table_create(linked_list_size(g_list) * 2 + 100);
    
    Node *current = g_list->head;
    while (current) {
        avl_tree_insert(g_avl_tree, clone_record(current->data));
        hash_table_insert(g_hash_table, clone_record(current->data));
        current = current->next;
    }
    
    printf("同步完成！\n");
    printf("链表: %d 条\n", linked_list_size(g_list));
    printf("AVL树: %d 条\n", avl_tree_size(g_avl_tree));
    printf("哈希表: %d 条\n", hash_table_size(g_hash_table));
}