#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "statistics.h"

static int find_course_index(CourseStatistics *stats, int size, const char *course_id) {
    for (int i = 0; i < size; i++) {
        if (strcmp(stats[i].course_id, course_id) == 0) {
            return i;
        }
    }
    return -1;
}

static int find_student_index(StudentStatistics *stats, int size, const char *student_id) {
    for (int i = 0; i < size; i++) {
        if (strcmp(stats[i].student_id, student_id) == 0) {
            return i;
        }
    }
    return -1;
}

static int find_college_index(CollegeStatistics *stats, int size, const char *college) {
    for (int i = 0; i < size; i++) {
        if (strcmp(stats[i].college, college) == 0) {
            return i;
        }
    }
    return -1;
}

static int find_semester_index(SemesterStatistics *stats, int size, const char *semester) {
    for (int i = 0; i < size; i++) {
        if (strcmp(stats[i].semester, semester) == 0) {
            return i;
        }
    }
    return -1;
}

static int compare_course_by_count(const void *a, const void *b) {
    const CourseStatistics *ca = (const CourseStatistics *)a;
    const CourseStatistics *cb = (const CourseStatistics *)b;
    return cb->student_count - ca->student_count;
}

static int compare_student_by_count(const void *a, const void *b) {
    const StudentStatistics *sa = (const StudentStatistics *)a;
    const StudentStatistics *sb = (const StudentStatistics *)b;
    return sb->course_count - sa->course_count;
}

static int compare_college_by_count(const void *a, const void *b) {
    const CollegeStatistics *ca = (const CollegeStatistics *)a;
    const CollegeStatistics *cb = (const CollegeStatistics *)b;
    return cb->student_count - ca->student_count;
}

static int compare_semester(const void *a, const void *b) {
    const SemesterStatistics *sa = (const SemesterStatistics *)a;
    const SemesterStatistics *sb = (const SemesterStatistics *)b;
    return strcmp(sa->semester, sb->semester);
}

CourseStatistics *statistics_by_course(const Record **records, int size, int *result_size) {
    if (!records || size <= 0) {
        if (result_size) *result_size = 0;
        return NULL;
    }
    
    CourseStatistics *stats = (CourseStatistics *)malloc(size * sizeof(CourseStatistics));
    if (!stats) {
        if (result_size) *result_size = 0;
        return NULL;
    }
    
    int count = 0;
    for (int i = 0; i < size; i++) {
        int idx = find_course_index(stats, count, records[i]->course_id);
        if (idx >= 0) {
            stats[idx].student_count++;
        } else {
            strncpy(stats[count].course_id, records[i]->course_id, COURSE_ID_LEN - 1);
            stats[count].course_id[COURSE_ID_LEN - 1] = '\0';
            strncpy(stats[count].course_name, records[i]->course_name, COURSE_NAME_LEN - 1);
            stats[count].course_name[COURSE_NAME_LEN - 1] = '\0';
            stats[count].student_count = 1;
            stats[count].capacity = 100;
            count++;
        }
    }
    
    for (int i = 0; i < count; i++) {
        stats[i].usage_rate = (float)stats[i].student_count / stats[i].capacity * 100;
    }
    
    qsort(stats, count, sizeof(CourseStatistics), compare_course_by_count);
    
    if (result_size) *result_size = count;
    return stats;
}

StudentStatistics *statistics_by_student(const Record **records, int size, int *result_size) {
    if (!records || size <= 0) {
        if (result_size) *result_size = 0;
        return NULL;
    }
    
    StudentStatistics *stats = (StudentStatistics *)malloc(size * sizeof(StudentStatistics));
    if (!stats) {
        if (result_size) *result_size = 0;
        return NULL;
    }
    
    int count = 0;
    for (int i = 0; i < size; i++) {
        int idx = find_student_index(stats, count, records[i]->student_id);
        if (idx >= 0) {
            stats[idx].course_count++;
            stats[idx].total_credit += records[i]->credit;
        } else {
            strncpy(stats[count].student_id, records[i]->student_id, STUDENT_ID_LEN - 1);
            stats[count].student_id[STUDENT_ID_LEN - 1] = '\0';
            strncpy(stats[count].name, records[i]->name, NAME_LEN - 1);
            stats[count].name[NAME_LEN - 1] = '\0';
            stats[count].course_count = 1;
            stats[count].total_credit = records[i]->credit;
            count++;
        }
    }
    
    qsort(stats, count, sizeof(StudentStatistics), compare_student_by_count);
    
    if (result_size) *result_size = count;
    return stats;
}

CollegeStatistics *statistics_by_college(const Record **records, int size, int *result_size) {
    if (!records || size <= 0) {
        if (result_size) *result_size = 0;
        return NULL;
    }
    
    CollegeStatistics *stats = (CollegeStatistics *)malloc(size * sizeof(CollegeStatistics));
    if (!stats) {
        if (result_size) *result_size = 0;
        return NULL;
    }
    
    int count = 0;
    for (int i = 0; i < size; i++) {
        int idx = find_college_index(stats, count, records[i]->college);
        if (idx >= 0) {
            stats[idx].student_count++;
        } else {
            strncpy(stats[count].college, records[i]->college, COLLEGE_LEN - 1);
            stats[count].college[COLLEGE_LEN - 1] = '\0';
            stats[count].student_count = 1;
            stats[count].course_count = 0;
            count++;
        }
    }
    
    for (int i = 0; i < count; i++) {
        int courses = 0;
        for (int j = 0; j < size; j++) {
            if (strcmp(records[j]->college, stats[i].college) == 0) {
                int found = 0;
                for (int k = 0; k < j; k++) {
                    if (strcmp(records[k]->course_id, records[j]->course_id) == 0 &&
                        strcmp(records[k]->college, stats[i].college) == 0) {
                        found = 1;
                        break;
                    }
                }
                if (!found) courses++;
            }
        }
        stats[i].course_count = courses;
    }
    
    qsort(stats, count, sizeof(CollegeStatistics), compare_college_by_count);
    
    if (result_size) *result_size = count;
    return stats;
}

SemesterStatistics *statistics_by_semester(const Record **records, int size, int *result_size) {
    if (!records || size <= 0) {
        if (result_size) *result_size = 0;
        return NULL;
    }
    
    SemesterStatistics *stats = (SemesterStatistics *)malloc(size * sizeof(SemesterStatistics));
    if (!stats) {
        if (result_size) *result_size = 0;
        return NULL;
    }
    
    int count = 0;
    for (int i = 0; i < size; i++) {
        int idx = find_semester_index(stats, count, records[i]->semester);
        if (idx >= 0) {
            stats[idx].student_count++;
        } else {
            strncpy(stats[count].semester, records[i]->semester, SEMESTER_LEN - 1);
            stats[count].semester[SEMESTER_LEN - 1] = '\0';
            stats[count].student_count = 1;
            stats[count].course_count = 0;
            count++;
        }
    }
    
    for (int i = 0; i < count; i++) {
        int courses = 0;
        for (int j = 0; j < size; j++) {
            if (strcmp(records[j]->semester, stats[i].semester) == 0) {
                int found = 0;
                for (int k = 0; k < j; k++) {
                    if (strcmp(records[k]->course_id, records[j]->course_id) == 0 &&
                        strcmp(records[k]->semester, stats[i].semester) == 0) {
                        found = 1;
                        break;
                    }
                }
                if (!found) courses++;
            }
        }
        stats[i].course_count = courses;
    }
    
    qsort(stats, count, sizeof(SemesterStatistics), compare_semester);
    
    if (result_size) *result_size = count;
    return stats;
}

ScoreDistribution statistics_score_distribution(const Record **records, int size) {
    ScoreDistribution dist = {0};
    
    if (!records || size <= 0) return dist;
    
    for (int i = 0; i < size; i++) {
        int score = records[i]->score;
        if (score >= 90) dist.excellent++;
        else if (score >= 80) dist.good++;
        else if (score >= 70) dist.medium++;
        else if (score >= 60) dist.pass++;
        else if (score >= 0) dist.fail++;
    }
    
    dist.total = size;
    return dist;
}

StatisticsResult *statistics_all(const Record **records, int size, const char *college_filter, int top_n) {
    if (!records || size <= 0) return NULL;
    
    StatisticsResult *result = (StatisticsResult *)malloc(sizeof(StatisticsResult));
    if (!result) return NULL;
    
    memset(result, 0, sizeof(StatisticsResult));
    
    result->courses = statistics_by_course(records, size, &result->course_count);
    result->students = statistics_by_student(records, size, &result->student_count);
    result->colleges = statistics_by_college(records, size, &result->college_count);
    result->semesters = statistics_by_semester(records, size, &result->semester_count);
    result->score_dist = statistics_score_distribution(records, size);
    
    return result;
}

void statistics_print_courses(const CourseStatistics *stats, int size) {
    if (!stats || size <= 0) return;
    
    printf("\n课程选课统计（按选课人数降序）:\n");
    printf("%-9s %-30s %-8s %-8s %-8s\n", "课程编号", "课程名称", "选课人数", "容量", "使用率");
    printf("-------------------------------------------------------------------------\n");
    
    for (int i = 0; i < size; i++) {
        printf("%-9s %-30s %-8d %-8d %-8.2f%%\n",
               stats[i].course_id,
               stats[i].course_name,
               stats[i].student_count,
               stats[i].capacity,
               stats[i].usage_rate);
    }
}

void statistics_print_students(const StudentStatistics *stats, int size) {
    if (!stats || size <= 0) return;
    
    int display_size = size > 10 ? 10 : size;
    
    printf("\n学生选课统计（按选课门数降序，前%d名）:\n", display_size);
    printf("%-13s %-10s %-8s %-8s\n", "学号", "姓名", "选课门数", "总学分");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < display_size; i++) {
        printf("%-13s %-10s %-8d %-8.1f\n",
               stats[i].student_id,
               stats[i].name,
               stats[i].course_count,
               stats[i].total_credit);
    }
}

void statistics_print_colleges(const CollegeStatistics *stats, int size) {
    if (!stats || size <= 0) return;
    
    printf("\n学院选课统计（按选课人数降序）:\n");
    printf("%-25s %-10s %-10s\n", "学院", "选课人数", "课程数");
    printf("------------------------------------------\n");
    
    for (int i = 0; i < size; i++) {
        printf("%-25s %-10d %-10d\n",
               stats[i].college,
               stats[i].student_count,
               stats[i].course_count);
    }
}

void statistics_print_semesters(const SemesterStatistics *stats, int size) {
    if (!stats || size <= 0) return;
    
    printf("\n学期选课统计:\n");
    printf("%-10s %-10s %-10s\n", "学期", "选课人数", "课程数");
    printf("------------------------------\n");
    
    for (int i = 0; i < size; i++) {
        printf("%-10s %-10d %-10d\n",
               stats[i].semester,
               stats[i].student_count,
               stats[i].course_count);
    }
}

void statistics_print_score_distribution(const ScoreDistribution *dist) {
    if (!dist) return;
    
    printf("\n成绩分布统计:\n");
    printf("优秀(90-100): %d人 (%.2f%%)\n", dist->excellent, dist->total > 0 ? (float)dist->excellent / dist->total * 100 : 0);
    printf("良好(80-89):  %d人 (%.2f%%)\n", dist->good, dist->total > 0 ? (float)dist->good / dist->total * 100 : 0);
    printf("中等(70-79):  %d人 (%.2f%%)\n", dist->medium, dist->total > 0 ? (float)dist->medium / dist->total * 100 : 0);
    printf("及格(60-69):  %d人 (%.2f%%)\n", dist->pass, dist->total > 0 ? (float)dist->pass / dist->total * 100 : 0);
    printf("不及格(<60):  %d人 (%.2f%%)\n", dist->fail, dist->total > 0 ? (float)dist->fail / dist->total * 100 : 0);
    printf("总计: %d人\n", dist->total);
}

void statistics_print(const StatisticsResult *result) {
    if (!result) return;
    
    statistics_print_courses(result->courses, result->course_count);
    statistics_print_students(result->students, result->student_count);
    statistics_print_colleges(result->colleges, result->college_count);
    statistics_print_semesters(result->semesters, result->semester_count);
    statistics_print_score_distribution(&result->score_dist);
}

void statistics_destroy(StatisticsResult *result) {
    if (!result) return;
    
    if (result->courses) free(result->courses);
    if (result->students) free(result->students);
    if (result->colleges) free(result->colleges);
    if (result->semesters) free(result->semesters);
    free(result);
}