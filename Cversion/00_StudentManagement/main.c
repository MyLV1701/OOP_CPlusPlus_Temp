#include "student_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void display_menu() {
    printf("\n========== Student Management System ==========\n");
    printf("1. Add Student\n");
    printf("2. Display All Students\n");
    printf("3. Search Student by ID\n");
    printf("4. Search Student by Name\n");
    printf("5. Update Student Information\n");
    printf("6. Delete Student\n");
    printf("7. Sort Students by ID\n");
    printf("8. Sort Students by Name\n");
    printf("9. Save to File\n");
    printf("10. Load from File\n");
    printf("0. Exit\n");
    printf("======================================\n");
    printf("Please select an option: ");
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // Clear input buffer
    }
}

void get_string_input(char* buffer, int max_length, const char* prompt) {
    printf("%s", prompt);
    if (fgets(buffer, max_length, stdin)) {
        char* newline = strchr(buffer, '\n');
        if (newline) {
            *newline = '\0';
        }
    }
}

int main() {
    StudentManager* manager = student_manager_create_with_file("students.txt");
    if (!manager) {
        printf("Failed to create student manager.\n");
        return 1;
    }

    int choice;
    char name[MAX_NAME_LENGTH], grade[MAX_GRADE_LENGTH];
    int id, age;

    printf("Welcome to Student Management System!\n");

    while (1) {
        display_menu();

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: {
                printf("\n--- Add Student ---\n");
                get_string_input(name, MAX_NAME_LENGTH, "Name: ");
                printf("Age: ");
                if (scanf("%d", &age) != 1) {
                    clear_input_buffer();
                    printf("Invalid age input.\n");
                    break;
                }
                clear_input_buffer();
                get_string_input(grade, MAX_GRADE_LENGTH, "Grade: ");

                student_manager_add_student(manager, name, age, grade);
                break;
            }

            case 2: {
                printf("\n--- Student List ---\n");
                student_manager_display_all_students(manager);
                break;
            }

            case 3: {
                printf("\n--- Search Student by ID ---\n");
                printf("Enter ID to search: ");
                if (scanf("%d", &id) != 1) {
                    clear_input_buffer();
                    printf("Invalid ID input.\n");
                    break;
                }
                clear_input_buffer();

                Student* student = student_manager_search_by_id(manager, id);
                if (student != NULL) {
                    printf("Search Result:\n");
                    student_display(student);
                } else {
                    printf("Student with ID %d not found.\n", id);
                }
                break;
            }

            case 4: {
                printf("\n--- Search Student by Name ---\n");
                get_string_input(name, MAX_NAME_LENGTH, "Enter name to search (partial match): ");

                Student* results[MAX_STUDENTS];
                int count = student_manager_search_by_name(manager, name, results, MAX_STUDENTS);
                if (count > 0) {
                    printf("Search Results (%d students):\n", count);
                    for (int i = 0; i < count; i++) {
                        student_display(results[i]);
                    }
                } else {
                    printf("No students found containing \"%s\".\n", name);
                }
                break;
            }

            case 5: {
                printf("\n--- Update Student Information ---\n");
                printf("Enter ID to update: ");
                if (scanf("%d", &id) != 1) {
                    clear_input_buffer();
                    printf("Invalid ID input.\n");
                    break;
                }
                clear_input_buffer();

                Student* student = student_manager_search_by_id(manager, id);
                if (student != NULL) {
                    printf("Current Information:\n");
                    student_display(student);
                    get_string_input(name, MAX_NAME_LENGTH, "\nNew Name: ");
                    printf("New Age: ");
                    if (scanf("%d", &age) != 1) {
                        clear_input_buffer();
                        printf("Invalid age input.\n");
                        break;
                    }
                    clear_input_buffer();
                    get_string_input(grade, MAX_GRADE_LENGTH, "New Grade: ");

                    student_manager_update_student(manager, id, name, age, grade);
                } else {
                    printf("Student with ID %d not found.\n", id);
                }
                break;
            }

            case 6: {
                printf("\n--- Delete Student ---\n");
                printf("Enter ID to delete: ");
                if (scanf("%d", &id) != 1) {
                    clear_input_buffer();
                    printf("Invalid ID input.\n");
                    break;
                }
                clear_input_buffer();

                Student* student = student_manager_search_by_id(manager, id);
                if (student != NULL) {
                    printf("Student to delete:\n");
                    student_display(student);
                    printf("Are you sure you want to delete? (y/N): ");
                    char confirm = getchar();
                    clear_input_buffer();

                    if (confirm == 'y' || confirm == 'Y') {
                        student_manager_delete_student(manager, id);
                    } else {
                        printf("Deletion cancelled.\n");
                    }
                } else {
                    printf("Student with ID %d not found.\n", id);
                }
                break;
            }

            case 7: {
                printf("\n--- Sort by ID ---\n");
                student_manager_sort_by_id(manager);
                student_manager_display_all_students(manager);
                break;
            }

            case 8: {
                printf("\n--- Sort by Name ---\n");
                student_manager_sort_by_name(manager);
                student_manager_display_all_students(manager);
                break;
            }

            case 9: {
                printf("\n--- Save to File ---\n");
                if (student_manager_save_to_file(manager)) {
                    printf("Save completed successfully.\n");
                } else {
                    printf("Save failed.\n");
                }
                break;
            }

            case 10: {
                printf("\n--- Load from File ---\n");
                if (student_manager_load_from_file(manager)) {
                    printf("Load completed successfully.\n");
                } else {
                    printf("Load failed.\n");
                }
                break;
            }

            case 0: {
                printf("\nAuto-saving...\n");
                student_manager_save_to_file(manager);
                printf("Thank you for using Student Management System!\n");
                student_manager_destroy(manager);
                return 0;
            }

            default: {
                printf("Invalid selection. Please enter a number between 0-10.\n");
                break;
            }
        }
    }

    student_manager_destroy(manager);
    return 0;
}