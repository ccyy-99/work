#ifndef QUERY_H
#define QUERY_H

#include "record.h"
#include "linked_list.h"

typedef struct {
    char course_name[COURSE_NAME_LEN];
    char semester[SEMESTER_LEN];
    char college[COLLEGE_LEN];
    int score_min;
    int score_max;
    int score_min_set;
    int score_max_set;
} FilterCriteria;

typedef struct {
    char field[32];
    int ascending;
} SortCriteria;

LinkedList *filter_linked_list(const LinkedList *list, const FilterCriteria *criteria);

LinkedList *sort_linked_list(const LinkedList *list, const SortCriteria *criteria, int count);

#endif