#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_GRADE_LENGTH 50

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    char grade[MAX_GRADE_LENGTH];
} Student;

Student* student_create(int id, const char* name, int age, const char* grade);
Student* student_create_empty();
void student_destroy(Student* student);

int student_get_id(const Student* student);
const char* student_get_name(const Student* student);
int student_get_age(const Student* student);
const char* student_get_grade(const Student* student);

void student_set_id(Student* student, int id);
void student_set_name(Student* student, const char* name);
void student_set_age(Student* student, int age);
void student_set_grade(Student* student, const char* grade);

void student_display(const Student* student);
void student_to_string(const Student* student, char* buffer, size_t buffer_size);
int student_from_string(Student* student, const char* data);

#endif