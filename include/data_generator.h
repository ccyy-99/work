#ifndef DATA_GENERATOR_H
#define DATA_GENERATOR_H

#include "record.h"
#include "linked_list.h"

void data_generator_srand(void);

void generate_student_id(char *buffer, int year, int index);

void generate_name(char *buffer);

void generate_college(char *buffer);

void generate_course(char *course_id, char *course_name, float *credit);

void generate_record(Record **record, int index, int year_offset);

LinkedList *generate_test_data(int count);

LinkedList *generate_test_data_performance(int count);

void generate_csv_file(const char *filename, int count);

#endif