#include "student.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Student* student_create(int id, const char* name, int age, const char* grade) {
    Student* student = malloc(sizeof(Student));
    if (student == NULL) {
        return NULL;
    }

    student->id = id;
    strncpy(student->name, name, MAX_NAME_LENGTH - 1);
    student->name[MAX_NAME_LENGTH - 1] = '\0';
    student->age = age;
    strncpy(student->grade, grade, MAX_GRADE_LENGTH - 1);
    student->grade[MAX_GRADE_LENGTH - 1] = '\0';

    return student;
}

Student* student_create_empty() {
    Student* student = malloc(sizeof(Student));
    if (student == NULL) {
        return NULL;
    }

    student->id = 0;
    student->name[0] = '\0';
    student->age = 0;
    student->grade[0] = '\0';

    return student;
}

void student_destroy(Student* student) {
    if (student != NULL) {
        free(student);
    }
}

int student_get_id(const Student* student) {
    return student ? student->id : 0;
}

const char* student_get_name(const Student* student) {
    return student ? student->name : "";
}

int student_get_age(const Student* student) {
    return student ? student->age : 0;
}

const char* student_get_grade(const Student* student) {
    return student ? student->grade : "";
}

void student_set_id(Student* student, int id) {
    if (student) {
        student->id = id;
    }
}

void student_set_name(Student* student, const char* name) {
    if (student && name) {
        strncpy(student->name, name, MAX_NAME_LENGTH - 1);
        student->name[MAX_NAME_LENGTH - 1] = '\0';
    }
}

void student_set_age(Student* student, int age) {
    if (student) {
        student->age = age;
    }
}

void student_set_grade(Student* student, const char* grade) {
    if (student && grade) {
        strncpy(student->grade, grade, MAX_GRADE_LENGTH - 1);
        student->grade[MAX_GRADE_LENGTH - 1] = '\0';
    }
}

void student_display(const Student* student) {
    if (student) {
        printf("ID: %d, Name: %s, Age: %d, Grade: %s\n",
               student->id, student->name, student->age, student->grade);
    }
}

void student_to_string(const Student* student, char* buffer, size_t buffer_size) {
    if (student && buffer) {
        snprintf(buffer, buffer_size, "%d,%s,%d,%s",
                student->id, student->name, student->age, student->grade);
    }
}

int student_from_string(Student* student, const char* data) {
    if (!student || !data) {
        return 0;
    }

    char temp_data[512];
    strncpy(temp_data, data, sizeof(temp_data) - 1);
    temp_data[sizeof(temp_data) - 1] = '\0';

    char* token = strtok(temp_data, ",");
    if (token) {
        student->id = atoi(token);
    } else {
        return 0;
    }

    token = strtok(NULL, ",");
    if (token) {
        strncpy(student->name, token, MAX_NAME_LENGTH - 1);
        student->name[MAX_NAME_LENGTH - 1] = '\0';
    } else {
        return 0;
    }

    token = strtok(NULL, ",");
    if (token) {
        student->age = atoi(token);
    } else {
        return 0;
    }

    token = strtok(NULL, ",");
    if (token) {
        strncpy(student->grade, token, MAX_GRADE_LENGTH - 1);
        student->grade[MAX_GRADE_LENGTH - 1] = '\0';
    } else {
        return 0;
    }

    return 1;
}