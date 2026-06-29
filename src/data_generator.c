#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "data_generator.h"

static const char *college_names[] = {
    "计算机科学与工程学院",
    "电子信息工程学院",
    "数学与统计学院",
    "物理科学学院",
    "化学工程学院",
    "经济管理学院",
    "外国语学院",
    "文学院",
    "法学院",
    "生命科学学院"
};

static const int college_count = sizeof(college_names) / sizeof(college_names[0]);

static const char *course_prefixes[] = {"CS", "EE", "MA", "PH", "CH", "EC", "EN", "LI", "LA", "BI"};

static const char *course_names[] = {
    "数据结构与算法", "操作系统", "计算机网络", "数据库系统",
    "计算机组成原理", "软件工程", "人工智能导论", "机器学习",
    "高等数学A(上)", "高等数学A(下)", "线性代数", "概率论与数理统计",
    "大学物理A(上)", "大学物理A(下)", "大学物理B(上)", "大学物理B(下)",
    "大学英语A(上)", "大学英语A(下)", "大学英语B(上)", "大学英语B(下)",
    "离散数学", "编译原理", "图形学", "并行计算",
    "信号与系统", "数字信号处理", "通信原理", "微电子学",
    "思修", "马原", "毛概", "近代史",
    "体育A", "体育B", "体育C", "体育D",
    "市场营销", "财务管理", "人力资源管理", "国际贸易",
    "语言学", "文学", "历史学", "哲学",
    "民法", "刑法", "商法", "国际法",
    "生物学", "遗传学", "生态学", "生物技术"
};

static const int course_count = sizeof(course_names) / sizeof(course_names[0]);

static const float credit_values[] = {1.0, 2.0, 2.5, 3.0, 3.5, 4.0};
static const int credit_count = sizeof(credit_values) / sizeof(credit_values[0]);

void data_generator_srand(void) {
    srand((unsigned int)time(NULL));
}

void generate_student_id(char *buffer, int year, int index) {
    sprintf(buffer, "%d%04d%04d", year, (index / 10000) + 1, index % 10000);
}

void generate_name(char *buffer) {
    static const char *surnames[] = {"张", "李", "王", "刘", "陈", "杨", "赵", "黄", "周", "吴",
                                      "徐", "孙", "马", "朱", "胡", "林", "郭", "何", "罗", "高"};
    static const char *names[] = {"伟", "强", "敏", "静", "磊", "洋", "勇", "军", "芳", "娜",
                                   "杰", "涛", "明", "丽", "平", "刚", "桂", "英", "华", "秀"};
    
    const char *surname = surnames[rand() % 20];
    const char *name1 = names[rand() % 20];
    const char *name2 = names[rand() % 20];
    
    sprintf(buffer, "%s%s%s", surname, name1, name2);
}

void generate_college(char *buffer) {
    strcpy(buffer, college_names[rand() % college_count]);
}

void generate_course(char *course_id, char *course_name, float *credit) {
    int idx = rand() % course_count;
    int prefix_idx = idx % 10;
    int course_num = (idx % 6) + 1;
    
    sprintf(course_id, "%s%d%03d", course_prefixes[prefix_idx], (idx / 10) + 1, course_num);
    strcpy(course_name, course_names[idx]);
    *credit = credit_values[rand() % credit_count];
}

void generate_record(Record **record, int index, int year_offset) {
    if (!record) return;
    
    char student_id[STUDENT_ID_LEN];
    char name[NAME_LEN];
    char college[COLLEGE_LEN];
    char course_id[COURSE_ID_LEN];
    char course_name[COURSE_NAME_LEN];
    float credit;
    char semester[SEMESTER_LEN];
    char selection_date[DATE_LEN];
    int score;
    
    int year = 2026 - year_offset;
    generate_student_id(student_id, year, index);
    generate_name(name);
    generate_college(college);
    generate_course(course_id, course_name, &credit);
    
    int course_year = 2023 + (rand() % 4);
    int term = (rand() % 2) + 1;
    sprintf(semester, "%d-%02d", course_year, term);
    
    int sel_year = course_year;
    int sel_month = (term == 1) ? (2 + rand() % 2) : (8 + rand() % 2);
    int sel_day = 1 + (rand() % 15);
    sprintf(selection_date, "%04d-%02d-%02d", sel_year, sel_month, sel_day);
    
    score = rand() % 101;
    
    *record = create_record(student_id, name, college, course_id, course_name,
                           credit, semester, selection_date, score);
}

LinkedList *generate_test_data(int count) {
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

LinkedList *generate_test_data_performance(int count) {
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

void generate_csv_file(const char *filename, int count) {
    FILE *fp = fopen(filename, "w");
    if (!fp) return;
    
    fprintf(fp, "学号,姓名,学院,课程编号,课程名称,学分,选课学期,选课日期,成绩\n");
    
    for (int i = 0; i < count; i++) {
        Record *record = NULL;
        int year_offset = rand() % 4;
        generate_record(&record, i, year_offset);
        
        if (record) {
            print_record_line(record, fp);
            destroy_record(record);
        }
    }
    
    fclose(fp);
}