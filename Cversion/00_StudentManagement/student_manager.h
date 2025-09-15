#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "student.h"

#define MAX_STUDENTS 1000
#define MAX_FILENAME_LENGTH 256

typedef struct {
    Student* students[MAX_STUDENTS];
    int student_count;
    int next_id;
    char filename[MAX_FILENAME_LENGTH];
} StudentManager;

StudentManager* student_manager_create();
StudentManager* student_manager_create_with_file(const char* filename);
void student_manager_destroy(StudentManager* manager);

void student_manager_add_student(StudentManager* manager, const char* name, int age, const char* grade);
void student_manager_display_all_students(const StudentManager* manager);
Student* student_manager_search_by_id(StudentManager* manager, int id);
int student_manager_search_by_name(StudentManager* manager, const char* name, Student** results, int max_results);
int student_manager_update_student(StudentManager* manager, int id, const char* name, int age, const char* grade);
int student_manager_delete_student(StudentManager* manager, int id);
void student_manager_sort_by_id(StudentManager* manager);
void student_manager_sort_by_name(StudentManager* manager);

int student_manager_save_to_file(const StudentManager* manager);
int student_manager_load_from_file(StudentManager* manager);

int student_manager_is_empty(const StudentManager* manager);
int student_manager_get_student_count(const StudentManager* manager);

#endif