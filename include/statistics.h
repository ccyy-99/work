#ifndef STATISTICS_H
#define STATISTICS_H

#include "record.h"

typedef struct {
    char course_id[COURSE_ID_LEN];
    char course_name[COURSE_NAME_LEN];
    int student_count;
    int capacity;
    float usage_rate;
} CourseStatistics;

typedef struct {
    char student_id[STUDENT_ID_LEN];
    char name[NAME_LEN];
    int course_count;
    float total_credit;
} StudentStatistics;

typedef struct {
    char college[COLLEGE_LEN];
    int student_count;
    int course_count;
} CollegeStatistics;

typedef struct {
    char semester[SEMESTER_LEN];
    int student_count;
    int course_count;
} SemesterStatistics;

typedef struct {
    int excellent;
    int good;
    int medium;
    int pass;
    int fail;
    int total;
} ScoreDistribution;

typedef struct {
    CourseStatistics *courses;
    int course_count;
    StudentStatistics *students;
    int student_count;
    CollegeStatistics *colleges;
    int college_count;
    SemesterStatistics *semesters;
    int semester_count;
    ScoreDistribution score_dist;
} StatisticsResult;

CourseStatistics *statistics_by_course(const Record **records, int size, int *result_size);

StudentStatistics *statistics_by_student(const Record **records, int size, int *result_size);

CollegeStatistics *statistics_by_college(const Record **records, int size, int *result_size);

SemesterStatistics *statistics_by_semester(const Record **records, int size, int *result_size);

ScoreDistribution statistics_score_distribution(const Record **records, int size);

StatisticsResult *statistics_all(const Record **records, int size, const char *college_filter, int top_n);

void statistics_print_courses(const CourseStatistics *stats, int size);

void statistics_print_students(const StudentStatistics *stats, int size);

void statistics_print_colleges(const CollegeStatistics *stats, int size);

void statistics_print_semesters(const SemesterStatistics *stats, int size);

void statistics_print_score_distribution(const ScoreDistribution *dist);

void statistics_print(const StatisticsResult *result);

void statistics_destroy(StatisticsResult *result);

#endif