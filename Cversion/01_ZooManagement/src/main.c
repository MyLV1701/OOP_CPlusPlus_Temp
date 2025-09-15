#include "../include/zoo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void display_menu() {
    printf("\n=== Zoo Management System ===\n");
    printf("1. Add new animal\n");
    printf("2. Display all animals\n");
    printf("3. Search animals\n");
    printf("4. Remove animal\n");
    printf("5. Display animal sounds\n");
    printf("6. Sort animals\n");
    printf("7. Save to file\n");
    printf("8. Load from file\n");
    printf("9. Exit\n");
    printf("Choose an option (1-9): ");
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

void add_animal_menu(Zoo* zoo) {
    printf("\n=== Add New Animal ===\n");
    printf("1. Dog\n");
    printf("2. Cat\n");
    printf("3. Lion\n");
    printf("4. Bird\n");
    printf("Choose animal type (1-4): ");

    int choice;
    if (scanf("%d", &choice) != 1) {
        clear_input_buffer();
        printf("Invalid input.\n");
        return;
    }
    clear_input_buffer();

    char name[MAX_NAME_LENGTH];
    int age;

    get_string_input(name, MAX_NAME_LENGTH, "Enter animal name: ");
    printf("Enter animal age: ");
    if (scanf("%d", &age) != 1) {
        clear_input_buffer();
        printf("Invalid age input.\n");
        return;
    }
    clear_input_buffer();

    Animal* animal = NULL;

    switch (choice) {
        case 1: {
            char breed[MAX_BREED_LENGTH];
            get_string_input(breed, MAX_BREED_LENGTH, "Enter dog breed: ");
            animal = dog_create(name, age, breed);
            break;
        }
        case 2: {
            char indoor;
            printf("Is it an indoor cat? (y/n): ");
            if (scanf("%c", &indoor) != 1) {
                clear_input_buffer();
                printf("Invalid input.\n");
                return;
            }
            clear_input_buffer();
            bool is_indoor = (indoor == 'y' || indoor == 'Y');
            animal = cat_create(name, age, is_indoor);
            break;
        }
        case 3: {
            char gender;
            printf("Is it male? (y/n): ");
            if (scanf("%c", &gender) != 1) {
                clear_input_buffer();
                printf("Invalid input.\n");
                return;
            }
            clear_input_buffer();
            bool is_male = (gender == 'y' || gender == 'Y');
            animal = lion_create(name, age, is_male);
            break;
        }
        case 4: {
            char species[MAX_SPECIES_LENGTH];
            char fly;
            double wingspan;
            get_string_input(species, MAX_SPECIES_LENGTH, "Enter bird species: ");
            printf("Can it fly? (y/n): ");
            if (scanf("%c", &fly) != 1) {
                clear_input_buffer();
                printf("Invalid input.\n");
                return;
            }
            clear_input_buffer();
            bool can_fly = (fly == 'y' || fly == 'Y');
            printf("Enter wingspan (cm): ");
            if (scanf("%lf", &wingspan) != 1) {
                clear_input_buffer();
                printf("Invalid wingspan input.\n");
                return;
            }
            clear_input_buffer();
            animal = bird_create(name, age, species, can_fly, wingspan);
            break;
        }
        default:
            printf("Invalid choice!\n");
            return;
    }

    if (animal) {
        zoo_add_animal(zoo, animal);
    } else {
        printf("Failed to create animal.\n");
    }
}

void search_menu(Zoo* zoo) {
    printf("\n=== Search Animals ===\n");
    printf("1. Search by name\n");
    printf("2. Search by type\n");
    printf("3. Search by species\n");
    printf("Choose search type (1-3): ");

    int choice;
    if (scanf("%d", &choice) != 1) {
        clear_input_buffer();
        printf("Invalid input.\n");
        return;
    }
    clear_input_buffer();

    char search_term[100];
    Animal* results[MAX_ANIMALS];
    int count = 0;

    switch (choice) {
        case 1:
            get_string_input(search_term, 100, "Enter name to search: ");
            count = zoo_search_by_name(zoo, search_term, results, MAX_ANIMALS);
            break;
        case 2:
            get_string_input(search_term, 100, "Enter type (Mammal/Bird): ");
            count = zoo_search_by_type(zoo, search_term, results, MAX_ANIMALS);
            break;
        case 3:
            get_string_input(search_term, 100, "Enter species (Dog/Cat/Lion/etc.): ");
            count = zoo_search_by_species(zoo, search_term, results, MAX_ANIMALS);
            break;
        default:
            printf("Invalid choice!\n");
            return;
    }

    if (count == 0) {
        printf("No animals found matching your search.\n");
    } else {
        printf("\n=== Search Results ===\n");
        for (int i = 0; i < count; i++) {
            printf("%d. ", i + 1);
            animal_display_info(results[i]);
            printf("---\n");
        }
    }
}

void sort_menu(Zoo* zoo) {
    printf("\n=== Sort Animals ===\n");
    printf("1. Sort by name\n");
    printf("2. Sort by age\n");
    printf("3. Sort by type\n");
    printf("Choose sort option (1-3): ");

    int choice;
    if (scanf("%d", &choice) != 1) {
        clear_input_buffer();
        printf("Invalid input.\n");
        return;
    }
    clear_input_buffer();

    switch (choice) {
        case 1:
            zoo_sort_by_name(zoo);
            break;
        case 2:
            zoo_sort_by_age(zoo);
            break;
        case 3:
            zoo_sort_by_type(zoo);
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }
}

int main() {
    Zoo* zoo = zoo_create();
    if (!zoo) {
        printf("Failed to create zoo.\n");
        return 1;
    }

    int choice;

    printf("Welcome to the Zoo Management System!\n");

    while (1) {
        display_menu();
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input! Please try again.\n");
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_animal_menu(zoo);
                break;
            case 2:
                zoo_display_all_animals(zoo);
                break;
            case 3:
                search_menu(zoo);
                break;
            case 4: {
                char name[MAX_NAME_LENGTH];
                get_string_input(name, MAX_NAME_LENGTH, "Enter name of animal to remove: ");
                zoo_remove_animal(zoo, name);
                break;
            }
            case 5:
                zoo_display_animal_sounds(zoo);
                break;
            case 6:
                sort_menu(zoo);
                break;
            case 7: {
                char filename[256];
                get_string_input(filename, 256, "Enter filename to save: ");
                zoo_save_to_file(zoo, filename);
                break;
            }
            case 8: {
                char filename[256];
                get_string_input(filename, 256, "Enter filename to load: ");
                zoo_load_from_file(zoo, filename);
                break;
            }
            case 9:
                printf("Thank you for using Zoo Management System!\n");
                zoo_destroy(zoo);
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }

        printf("\nPress Enter to continue...");
        getchar();
    }

    zoo_destroy(zoo);
    return 0;
}