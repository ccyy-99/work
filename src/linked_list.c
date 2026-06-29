#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linked_list.h"

LinkedList *linked_list_create(void) {
    LinkedList *list = (LinkedList *)malloc(sizeof(LinkedList));
    if (!list) return NULL;
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void linked_list_destroy(LinkedList *list) {
    if (!list) return;
    linked_list_clear(list);
    free(list);
}

int linked_list_size(const LinkedList *list) {
    return list ? list->size : 0;
}

void linked_list_insert(LinkedList *list, Record *data) {
    if (!list || !data) return;
    
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) return;
    
    node->data = data;
    node->prev = list->tail;
    node->next = NULL;
    
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    list->tail = node;
    list->size++;
}

Record *linked_list_find(const LinkedList *list, const char *student_id, const char *course_id) {
    if (!list || !student_id || !course_id) return NULL;
    
    Node *current = list->head;
    while (current) {
        if (strcmp(current->data->student_id, student_id) == 0 &&
            strcmp(current->data->course_id, course_id) == 0) {
            return current->data;
        }
        current = current->next;
    }
    return NULL;
}

Record *linked_list_find_by_student_id(const LinkedList *list, const char *student_id) {
    if (!list || !student_id) return NULL;
    
    Node *current = list->head;
    while (current) {
        if (strcmp(current->data->student_id, student_id) == 0) {
            return current->data;
        }
        current = current->next;
    }
    return NULL;
}

LinkedList *linked_list_find_by_course_name(const LinkedList *list, const char *course_name) {
    if (!list || !course_name) return NULL;
    
    LinkedList *result = linked_list_create();
    if (!result) return NULL;
    
    Node *current = list->head;
    while (current) {
        if (strstr(current->data->course_name, course_name)) {
            linked_list_insert(result, clone_record(current->data));
        }
        current = current->next;
    }
    return result;
}

LinkedList *linked_list_find_by_name(const LinkedList *list, const char *name) {
    if (!list || !name) return NULL;
    
    LinkedList *result = linked_list_create();
    if (!result) return NULL;
    
    Node *current = list->head;
    while (current) {
        if (strstr(current->data->name, name)) {
            linked_list_insert(result, clone_record(current->data));
        }
        current = current->next;
    }
    return result;
}

int linked_list_delete(LinkedList *list, const char *student_id, const char *course_id) {
    if (!list || !student_id || !course_id) return 0;
    
    Node *current = list->head;
    while (current) {
        if (strcmp(current->data->student_id, student_id) == 0 &&
            strcmp(current->data->course_id, course_id) == 0) {
            if (current->prev) {
                current->prev->next = current->next;
            } else {
                list->head = current->next;
            }
            if (current->next) {
                current->next->prev = current->prev;
            } else {
                list->tail = current->prev;
            }
            destroy_record(current->data);
            free(current);
            list->size--;
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void linked_list_clear(LinkedList *list) {
    if (!list) return;
    
    Node *current = list->head;
    while (current) {
        Node *next = current->next;
        destroy_record(current->data);
        free(current);
        current = next;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

Record **linked_list_to_array(const LinkedList *list, int *size) {
    if (!list) {
        if (size) *size = 0;
        return NULL;
    }
    
    int count = linked_list_size(list);
    Record **array = (Record **)malloc(count * sizeof(Record *));
    if (!array) {
        if (size) *size = 0;
        return NULL;
    }
    
    Node *current = list->head;
    for (int i = 0; i < count && current; i++) {
        array[i] = current->data;
        current = current->next;
    }
    
    if (size) *size = count;
    return array;
}

int linked_list_import_from_csv(LinkedList **list, const char *filename) {
    if (!filename) return -1;
    
    FILE *fp = fopen(filename, "r");
    if (!fp) return -1;
    
    if (*list) {
        linked_list_destroy(*list);
    }
    *list = linked_list_create();
    if (!*list) {
        fclose(fp);
        return -1;
    }
    
    char line[1024];
    if (fgets(line, sizeof(line), fp)) {
    }
    
    int count = 0;
    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\r\n")] = '\0';
        
        char student_id[STUDENT_ID_LEN];
        char name[NAME_LEN];
        char college[COLLEGE_LEN];
        char course_id[COURSE_ID_LEN];
        char course_name[COURSE_NAME_LEN];
        float credit;
        char semester[SEMESTER_LEN];
        char selection_date[DATE_LEN];
        int score;
        
        if (sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%f,%[^,],%[^,],%d",
                   student_id, name, college, course_id, course_name,
                   &credit, semester, selection_date, &score) == 9) {
            Record *record = create_record(student_id, name, college, course_id,
                                           course_name, credit, semester, selection_date, score);
            if (record) {
                linked_list_insert(*list, record);
                count++;
            }
        }
    }
    
    fclose(fp);
    return count;
}

int linked_list_export_to_csv(const LinkedList *list, const char *filename) {
    if (!list || !filename) return -1;
    
    FILE *fp = fopen(filename, "w");
    if (!fp) return -1;
    
    fprintf(fp, "学号,姓名,学院,课程编号,课程名称,学分,选课学期,选课日期,成绩\n");
    
    Node *current = list->head;
    int count = 0;
    while (current) {
        print_record_line(current->data, fp);
        count++;
        current = current->next;
    }
    
    fclose(fp);
    return count;
}