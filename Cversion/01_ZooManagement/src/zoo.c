#include "../include/zoo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int compare_animals_by_name(const void* a, const void* b);
static int compare_animals_by_age(const void* a, const void* b);
static int compare_animals_by_type(const void* a, const void* b);

Zoo* zoo_create() {
    Zoo* zoo = malloc(sizeof(Zoo));
    if (!zoo) {
        return NULL;
    }

    for (int i = 0; i < MAX_ANIMALS; i++) {
        zoo->animals[i] = NULL;
    }
    zoo->animal_count = 0;

    return zoo;
}

void zoo_destroy(Zoo* zoo) {
    if (zoo) {
        for (int i = 0; i < zoo->animal_count; i++) {
            if (zoo->animals[i]) {
                animal_destroy(zoo->animals[i]);
            }
        }
        free(zoo);
    }
}

void zoo_add_animal(Zoo* zoo, Animal* animal) {
    if (!zoo || !animal || zoo->animal_count >= MAX_ANIMALS) {
        printf("Cannot add animal: zoo full or invalid parameters.\n");
        return;
    }

    zoo->animals[zoo->animal_count] = animal;
    zoo->animal_count++;
    printf("Animal '%s' added successfully to the zoo.\n", animal_get_name(animal));
}

int zoo_remove_animal(Zoo* zoo, const char* name) {
    if (!zoo || !name) {
        return 0;
    }

    for (int i = 0; i < zoo->animal_count; i++) {
        if (strcmp(animal_get_name(zoo->animals[i]), name) == 0) {
            printf("Removing animal: %s\n", name);
            animal_destroy(zoo->animals[i]);

            for (int j = i; j < zoo->animal_count - 1; j++) {
                zoo->animals[j] = zoo->animals[j + 1];
            }
            zoo->animal_count--;
            printf("Animal removed successfully.\n");
            return 1;
        }
    }

    printf("Animal '%s' not found in the zoo.\n", name);
    return 0;
}

void zoo_display_all_animals(const Zoo* zoo) {
    if (!zoo || zoo->animal_count == 0) {
        printf("The zoo is empty.\n");
        return;
    }

    printf("\n=== Zoo Animal List ===\n");
    for (int i = 0; i < zoo->animal_count; i++) {
        printf("%d. ", i + 1);
        animal_display_info(zoo->animals[i]);
    }
    printf("Total animals: %d\n", zoo->animal_count);
}

void zoo_display_animal_sounds(const Zoo* zoo) {
    if (!zoo || zoo->animal_count == 0) {
        printf("The zoo is empty.\n");
        return;
    }

    printf("\n=== Animal Sounds ===\n");
    for (int i = 0; i < zoo->animal_count; i++) {
        printf("%s says: ", animal_get_name(zoo->animals[i]));
        animal_make_sound(zoo->animals[i]);
    }
}

int zoo_search_by_name(const Zoo* zoo, const char* name, Animal** results, int max_results) {
    if (!zoo || !name || !results) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < zoo->animal_count && count < max_results; i++) {
        if (strstr(animal_get_name(zoo->animals[i]), name) != NULL) {
            results[count] = zoo->animals[i];
            count++;
        }
    }
    return count;
}

int zoo_search_by_type(const Zoo* zoo, const char* type, Animal** results, int max_results) {
    if (!zoo || !type || !results) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < zoo->animal_count && count < max_results; i++) {
        if (strstr(animal_get_type(zoo->animals[i]), type) != NULL) {
            results[count] = zoo->animals[i];
            count++;
        }
    }
    return count;
}

int zoo_search_by_species(const Zoo* zoo, const char* species, Animal** results, int max_results) {
    if (!zoo || !species || !results) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < zoo->animal_count && count < max_results; i++) {
        if (strstr(animal_get_species(zoo->animals[i]), species) != NULL) {
            results[count] = zoo->animals[i];
            count++;
        }
    }
    return count;
}

void zoo_sort_by_name(Zoo* zoo) {
    if (zoo && zoo->animal_count > 1) {
        qsort(zoo->animals, zoo->animal_count, sizeof(Animal*), compare_animals_by_name);
        printf("Animals sorted by name.\n");
    }
}

void zoo_sort_by_age(Zoo* zoo) {
    if (zoo && zoo->animal_count > 1) {
        qsort(zoo->animals, zoo->animal_count, sizeof(Animal*), compare_animals_by_age);
        printf("Animals sorted by age.\n");
    }
}

void zoo_sort_by_type(Zoo* zoo) {
    if (zoo && zoo->animal_count > 1) {
        qsort(zoo->animals, zoo->animal_count, sizeof(Animal*), compare_animals_by_type);
        printf("Animals sorted by type.\n");
    }
}

void zoo_save_to_file(const Zoo* zoo, const char* filename) {
    if (!zoo || !filename) {
        printf("Invalid parameters for saving to file.\n");
        return;
    }

    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Failed to open file '%s' for writing.\n", filename);
        return;
    }

    for (int i = 0; i < zoo->animal_count; i++) {
        char* file_string = animal_get_file_string(zoo->animals[i]);
        if (file_string) {
            fprintf(file, "%s\n", file_string);
            free(file_string);
        }
    }

    fclose(file);
    printf("Zoo data saved to '%s' successfully.\n", filename);
}

void zoo_load_from_file(Zoo* zoo, const char* filename) {
    if (!zoo || !filename) {
        printf("Invalid parameters for loading from file.\n");
        return;
    }

    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Failed to open file '%s' for reading.\n", filename);
        return;
    }

    // Clear existing animals
    for (int i = 0; i < zoo->animal_count; i++) {
        if (zoo->animals[i]) {
            animal_destroy(zoo->animals[i]);
            zoo->animals[i] = NULL;
        }
    }
    zoo->animal_count = 0;

    char line[512];
    while (fgets(line, sizeof(line), file) && zoo->animal_count < MAX_ANIMALS) {
        // Remove newline
        char* newline = strchr(line, '\n');
        if (newline) {
            *newline = '\0';
        }

        if (strlen(line) > 0) {
            // Parse the line to create animal
            char* token = strtok(line, ",");
            if (token) {
                Animal* animal = NULL;
                if (strcmp(token, "Dog") == 0) {
                    char* name = strtok(NULL, ",");
                    char* age_str = strtok(NULL, ",");
                    char* breed = strtok(NULL, ",");
                    if (name && age_str && breed) {
                        animal = dog_create(name, atoi(age_str), breed);
                    }
                } else if (strcmp(token, "Cat") == 0) {
                    char* name = strtok(NULL, ",");
                    char* age_str = strtok(NULL, ",");
                    char* indoor_str = strtok(NULL, ",");
                    if (name && age_str && indoor_str) {
                        bool is_indoor = strcmp(indoor_str, "Indoor") == 0;
                        animal = cat_create(name, atoi(age_str), is_indoor);
                    }
                } else if (strcmp(token, "Lion") == 0) {
                    char* name = strtok(NULL, ",");
                    char* age_str = strtok(NULL, ",");
                    char* gender_str = strtok(NULL, ",");
                    if (name && age_str && gender_str) {
                        bool is_male = strcmp(gender_str, "Male") == 0;
                        animal = lion_create(name, atoi(age_str), is_male);
                    }
                } else if (strcmp(token, "Bird") == 0) {
                    char* name = strtok(NULL, ",");
                    char* age_str = strtok(NULL, ",");
                    char* species = strtok(NULL, ",");
                    char* fly_str = strtok(NULL, ",");
                    char* wingspan_str = strtok(NULL, ",");
                    if (name && age_str && species && fly_str && wingspan_str) {
                        bool can_fly = strcmp(fly_str, "CanFly") == 0;
                        double wingspan = atof(wingspan_str);
                        animal = bird_create(name, atoi(age_str), species, can_fly, wingspan);
                    }
                }

                if (animal) {
                    zoo->animals[zoo->animal_count] = animal;
                    zoo->animal_count++;
                }
            }
        }
    }

    fclose(file);
    printf("Zoo data loaded from '%s' successfully. Animals loaded: %d\n", filename, zoo->animal_count);
}

int zoo_get_animal_count(const Zoo* zoo) {
    return zoo ? zoo->animal_count : 0;
}

int zoo_is_empty(const Zoo* zoo) {
    return zoo ? (zoo->animal_count == 0) : 1;
}

static int compare_animals_by_name(const void* a, const void* b) {
    Animal* animal_a = *(Animal**)a;
    Animal* animal_b = *(Animal**)b;
    return strcmp(animal_get_name(animal_a), animal_get_name(animal_b));
}

static int compare_animals_by_age(const void* a, const void* b) {
    Animal* animal_a = *(Animal**)a;
    Animal* animal_b = *(Animal**)b;
    return animal_get_age(animal_a) - animal_get_age(animal_b);
}

static int compare_animals_by_type(const void* a, const void* b) {
    Animal* animal_a = *(Animal**)a;
    Animal* animal_b = *(Animal**)b;
    return strcmp(animal_get_type(animal_a), animal_get_type(animal_b));
}