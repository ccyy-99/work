#ifndef RECORD_H
#define RECORD_H

#include <stdio.h>

#define STUDENT_ID_LEN 13
#define NAME_LEN 51
#define COLLEGE_LEN 101
#define COURSE_ID_LEN 9
#define COURSE_NAME_LEN 101
#define SEMESTER_LEN 11
#define DATE_LEN 12

typedef struct {
    char student_id[STUDENT_ID_LEN];
    char name[NAME_LEN];
    char college[COLLEGE_LEN];
    char course_id[COURSE_ID_LEN];
    char course_name[COURSE_NAME_LEN];
    float credit;
    char semester[SEMESTER_LEN];
    char selection_date[DATE_LEN];
    int score;
} Record;

Record *create_record(const char *student_id, const char *name, const char *college,
                      const char *course_id, const char *course_name, float credit,
                      const char *semester, const char *selection_date, int score);

void destroy_record(Record *record);

Record *clone_record(const Record *record);

void print_record(const Record *record);

void print_record_header(void);

void print_record_line(const Record *record, FILE *fp);

int compare_by_score(const void *a, const void *b);

int compare_by_student_id(const void *a, const void *b);

int compare_by_selection_date(const void *a, const void *b);

int date_compare(const char *date1, const char *date2);

#endif