#include "student_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int compare_students_by_id(const void* a, const void* b);
static int compare_students_by_name(const void* a, const void* b);
static int generate_next_id(StudentManager* manager);

StudentManager* student_manager_create() {
    StudentManager* manager = malloc(sizeof(StudentManager));
    if (manager == NULL) {
        return NULL;
    }

    for (int i = 0; i < MAX_STUDENTS; i++) {
        manager->students[i] = NULL;
    }
    manager->student_count = 0;
    manager->next_id = 1;
    strcpy(manager->filename, "students.txt");

    return manager;
}

StudentManager* student_manager_create_with_file(const char* filename) {
    StudentManager* manager = student_manager_create();
    if (manager && filename) {
        strncpy(manager->filename, filename, MAX_FILENAME_LENGTH - 1);
        manager->filename[MAX_FILENAME_LENGTH - 1] = '\0';
        student_manager_load_from_file(manager);
    }
    return manager;
}

void student_manager_destroy(StudentManager* manager) {
    if (manager) {
        for (int i = 0; i < manager->student_count; i++) {
            student_destroy(manager->students[i]);
        }
        free(manager);
    }
}

void student_manager_add_student(StudentManager* manager, const char* name, int age, const char* grade) {
    if (!manager || manager->student_count >= MAX_STUDENTS) {
        printf("Cannot add student: manager full or invalid.\n");
        return;
    }

    int id = generate_next_id(manager);
    Student* student = student_create(id, name, age, grade);
    if (student) {
        manager->students[manager->student_count] = student;
        manager->student_count++;
        printf("Student added successfully. ID: %d\n", id);
    } else {
        printf("Failed to create student.\n");
    }
}

void student_manager_display_all_students(const StudentManager* manager) {
    if (!manager || manager->student_count == 0) {
        printf("No students registered.\n");
        return;
    }

    printf("\n=== Student List ===\n");
    for (int i = 0; i < manager->student_count; i++) {
        student_display(manager->students[i]);
    }
    printf("Total: %d students\n", manager->student_count);
}

Student* student_manager_search_by_id(StudentManager* manager, int id) {
    if (!manager) {
        return NULL;
    }

    for (int i = 0; i < manager->student_count; i++) {
        if (student_get_id(manager->students[i]) == id) {
            return manager->students[i];
        }
    }
    return NULL;
}

int student_manager_search_by_name(StudentManager* manager, const char* name, Student** results, int max_results) {
    if (!manager || !name || !results) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < manager->student_count && count < max_results; i++) {
        if (strstr(student_get_name(manager->students[i]), name) != NULL) {
            results[count] = manager->students[i];
            count++;
        }
    }
    return count;
}

int student_manager_update_student(StudentManager* manager, int id, const char* name, int age, const char* grade) {
    Student* student = student_manager_search_by_id(manager, id);
    if (student) {
        student_set_name(student, name);
        student_set_age(student, age);
        student_set_grade(student, grade);
        printf("Student information updated successfully.\n");
        return 1;
    }
    printf("Student with ID %d not found.\n", id);
    return 0;
}

int student_manager_delete_student(StudentManager* manager, int id) {
    if (!manager) {
        return 0;
    }

    for (int i = 0; i < manager->student_count; i++) {
        if (student_get_id(manager->students[i]) == id) {
            student_destroy(manager->students[i]);

            for (int j = i; j < manager->student_count - 1; j++) {
                manager->students[j] = manager->students[j + 1];
            }
            manager->student_count--;
            printf("Student deleted successfully. ID: %d\n", id);
            return 1;
        }
    }
    printf("Student with ID %d not found.\n", id);
    return 0;
}

void student_manager_sort_by_id(StudentManager* manager) {
    if (manager && manager->student_count > 1) {
        qsort(manager->students, manager->student_count, sizeof(Student*), compare_students_by_id);
        printf("Students sorted by ID.\n");
    }
}

void student_manager_sort_by_name(StudentManager* manager) {
    if (manager && manager->student_count > 1) {
        qsort(manager->students, manager->student_count, sizeof(Student*), compare_students_by_name);
        printf("Students sorted by name.\n");
    }
}

int student_manager_save_to_file(const StudentManager* manager) {
    if (!manager) {
        return 0;
    }

    FILE* file = fopen(manager->filename, "w");
    if (!file) {
        printf("Failed to save to file.\n");
        return 0;
    }

    for (int i = 0; i < manager->student_count; i++) {
        char buffer[512];
        student_to_string(manager->students[i], buffer, sizeof(buffer));
        fprintf(file, "%s\n", buffer);
    }

    fclose(file);
    printf("Data saved to file: %s\n", manager->filename);
    return 1;
}

int student_manager_load_from_file(StudentManager* manager) {
    if (!manager) {
        return 0;
    }

    FILE* file = fopen(manager->filename, "r");
    if (!file) {
        return 0;
    }

    for (int i = 0; i < manager->student_count; i++) {
        student_destroy(manager->students[i]);
        manager->students[i] = NULL;
    }
    manager->student_count = 0;

    char line[512];
    int max_id = 0;

    while (fgets(line, sizeof(line), file) && manager->student_count < MAX_STUDENTS) {
        char* newline = strchr(line, '\n');
        if (newline) {
            *newline = '\0';
        }

        if (strlen(line) > 0) {
            Student* student = student_create_empty();
            if (student && student_from_string(student, line)) {
                manager->students[manager->student_count] = student;
                manager->student_count++;
                int id = student_get_id(student);
                if (id > max_id) {
                    max_id = id;
                }
            } else if (student) {
                student_destroy(student);
            }
        }
    }

    manager->next_id = max_id + 1;
    fclose(file);

    if (manager->student_count > 0) {
        printf("Data loaded from file: %s\n", manager->filename);
        printf("Number of students loaded: %d\n", manager->student_count);
    }
    return 1;
}

int student_manager_is_empty(const StudentManager* manager) {
    return manager ? (manager->student_count == 0) : 1;
}

int student_manager_get_student_count(const StudentManager* manager) {
    return manager ? manager->student_count : 0;
}

static int generate_next_id(StudentManager* manager) {
    return manager->next_id++;
}

static int compare_students_by_id(const void* a, const void* b) {
    Student* student_a = *(Student**)a;
    Student* student_b = *(Student**)b;
    return student_get_id(student_a) - student_get_id(student_b);
}

static int compare_students_by_name(const void* a, const void* b) {
    Student* student_a = *(Student**)a;
    Student* student_b = *(Student**)b;
    return strcmp(student_get_name(student_a), student_get_name(student_b));
}