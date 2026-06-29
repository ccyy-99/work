#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "record.h"

Record *create_record(const char *student_id, const char *name, const char *college,
                      const char *course_id, const char *course_name, float credit,
                      const char *semester, const char *selection_date, int score) {
    Record *record = (Record *)malloc(sizeof(Record));
    if (!record) return NULL;
    
    strncpy(record->student_id, student_id, STUDENT_ID_LEN - 1);
    record->student_id[STUDENT_ID_LEN - 1] = '\0';
    
    strncpy(record->name, name, NAME_LEN - 1);
    record->name[NAME_LEN - 1] = '\0';
    
    strncpy(record->college, college, COLLEGE_LEN - 1);
    record->college[COLLEGE_LEN - 1] = '\0';
    
    strncpy(record->course_id, course_id, COURSE_ID_LEN - 1);
    record->course_id[COURSE_ID_LEN - 1] = '\0';
    
    strncpy(record->course_name, course_name, COURSE_NAME_LEN - 1);
    record->course_name[COURSE_NAME_LEN - 1] = '\0';
    
    record->credit = credit;
    
    strncpy(record->semester, semester, SEMESTER_LEN - 1);
    record->semester[SEMESTER_LEN - 1] = '\0';
    
    strncpy(record->selection_date, selection_date, DATE_LEN - 1);
    record->selection_date[DATE_LEN - 1] = '\0';
    
    record->score = score;
    
    return record;
}

void destroy_record(Record *record) {
    if (record) {
        free(record);
    }
}

Record *clone_record(const Record *record) {
    if (!record) return NULL;
    return create_record(record->student_id, record->name, record->college,
                         record->course_id, record->course_name, record->credit,
                         record->semester, record->selection_date, record->score);
}

void print_record_header(void) {
    printf("%-13s %-10s %-20s %-9s %-25s %-6s %-10s %-12s %-6s\n",
           "学号", "姓名", "学院", "课程编号", "课程名称", "学分", "学期", "选课日期", "成绩");
    printf("--------------------------------------------------------------------------------------------------------\n");
}

void print_record(const Record *record) {
    if (!record) return;
    printf("%-13s %-10s %-20s %-9s %-25s %-6.1f %-10s %-12s %-6d\n",
           record->student_id,
           record->name,
           record->college,
           record->course_id,
           record->course_name,
           record->credit,
           record->semester,
           record->selection_date,
           record->score);
}

void print_record_line(const Record *record, FILE *fp) {
    if (!record || !fp) return;
    fprintf(fp, "%s,%s,%s,%s,%s,%.1f,%s,%s,%d\n",
            record->student_id,
            record->name,
            record->college,
            record->course_id,
            record->course_name,
            record->credit,
            record->semester,
            record->selection_date,
            record->score);
}

int compare_by_score(const void *a, const void *b) {
    const Record *ra = *(const Record **)a;
    const Record *rb = *(const Record **)b;
    return ra->score - rb->score;
}

int compare_by_student_id(const void *a, const void *b) {
    const Record *ra = *(const Record **)a;
    const Record *rb = *(const Record **)b;
    return strcmp(ra->student_id, rb->student_id);
}

int compare_by_selection_date(const void *a, const void *b) {
    const Record *ra = *(const Record **)a;
    const Record *rb = *(const Record **)b;
    return date_compare(ra->selection_date, rb->selection_date);
}

int date_compare(const char *date1, const char *date2) {
    if (!date1 || !date2) return 0;
    
    int year1, month1, day1;
    int year2, month2, day2;
    
    if (sscanf(date1, "%d-%d-%d", &year1, &month1, &day1) != 3) return 0;
    if (sscanf(date2, "%d-%d-%d", &year2, &month2, &day2) != 3) return 0;
    
    if (year1 != year2) return year1 - year2;
    if (month1 != month2) return month1 - month2;
    return day1 - day2;
}