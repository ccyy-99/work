#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "query.h"

static int match_criteria(const Record *record, const FilterCriteria *criteria) {
    if (!record || !criteria) return 0;
    
    if (criteria->course_name[0] != '\0') {
        if (!strstr(record->course_name, criteria->course_name)) {
            return 0;
        }
    }
    
    if (criteria->semester[0] != '\0') {
        if (strcmp(record->semester, criteria->semester) != 0) {
            return 0;
        }
    }
    
    if (criteria->college[0] != '\0') {
        if (strcmp(record->college, criteria->college) != 0) {
            return 0;
        }
    }
    
    if (criteria->score_min_set && record->score < criteria->score_min) {
        return 0;
    }
    
    if (criteria->score_max_set && record->score > criteria->score_max) {
        return 0;
    }
    
    return 1;
}

static int compare_sort_criteria(const void *a, const void *b, const SortCriteria *criteria, int count) {
    const Record *ra = *(const Record **)a;
    const Record *rb = *(const Record **)b;
    
    for (int i = 0; i < count; i++) {
        int cmp = 0;
        if (strcmp(criteria[i].field, "score") == 0) {
            cmp = ra->score - rb->score;
        } else if (strcmp(criteria[i].field, "student_id") == 0) {
            cmp = strcmp(ra->student_id, rb->student_id);
        } else if (strcmp(criteria[i].field, "selection_date") == 0) {
            cmp = date_compare(ra->selection_date, rb->selection_date);
        } else if (strcmp(criteria[i].field, "name") == 0) {
            cmp = strcmp(ra->name, rb->name);
        } else if (strcmp(criteria[i].field, "course_name") == 0) {
            cmp = strcmp(ra->course_name, rb->course_name);
        } else if (strcmp(criteria[i].field, "college") == 0) {
            cmp = strcmp(ra->college, rb->college);
        }
        
        if (cmp != 0) {
            return criteria[i].ascending ? cmp : -cmp;
        }
    }
    
    return 0;
}

LinkedList *filter_linked_list(const LinkedList *list, const FilterCriteria *criteria) {
    if (!list || !criteria) return NULL;
    
    LinkedList *result = linked_list_create();
    if (!result) return NULL;
    
    Node *current = list->head;
    while (current) {
        if (match_criteria(current->data, criteria)) {
            linked_list_insert(result, clone_record(current->data));
        }
        current = current->next;
    }
    
    return result;
}

LinkedList *sort_linked_list(const LinkedList *list, const SortCriteria *criteria, int count) {
    if (!list || !criteria || count <= 0) return NULL;
    
    int size;
    Record **array = linked_list_to_array(list, &size);
    if (!array) return NULL;
    
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            int cmp = compare_sort_criteria(&array[i], &array[j], criteria, count);
            if (cmp > 0) {
                Record *temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
    
    LinkedList *result = linked_list_create();
    if (!result) {
        free(array);
        return NULL;
    }
    
    for (int i = 0; i < size; i++) {
        linked_list_insert(result, clone_record(array[i]));
    }
    
    free(array);
    return result;
}