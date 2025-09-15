#include "../include/lion.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const AnimalVTable lion_vtable = {
    .make_sound = lion_make_sound,
    .display_info = lion_display_info,
    .get_file_string = lion_get_file_string,
    .destroy = lion_destroy
};

Animal* lion_create(const char* name, int age, bool is_male) {
    Animal* animal = animal_create_base(name, age, "Mammal", "Lion", ANIMAL_LION);
    if (!animal) {
        return NULL;
    }

    LionData* lion_data = malloc(sizeof(LionData));
    if (!lion_data) {
        free(animal);
        return NULL;
    }

    lion_data->is_male = is_male;

    animal->specific_data = lion_data;
    animal->vtable = &lion_vtable;

    return animal;
}

void lion_make_sound(const Animal* animal) {
    printf("Roar!\n");
}

void lion_display_info(const Animal* animal) {
    if (!animal || animal->animal_type != ANIMAL_LION) {
        return;
    }

    LionData* lion_data = (LionData*)animal->specific_data;
    printf("Lion - Name: %s, Age: %d, Gender: %s\n",
           animal->name, animal->age,
           (lion_data && lion_data->is_male) ? "Male" : "Female");
}

char* lion_get_file_string(const Animal* animal) {
    if (!animal || animal->animal_type != ANIMAL_LION) {
        return NULL;
    }

    LionData* lion_data = (LionData*)animal->specific_data;
    char* result = malloc(256);
    if (result) {
        snprintf(result, 256, "Lion,%s,%d,%s",
                animal->name, animal->age,
                (lion_data && lion_data->is_male) ? "Male" : "Female");
    }
    return result;
}

void lion_destroy(Animal* animal) {
    // Specific cleanup for lion, base animal cleanup handled by animal_destroy
}

bool lion_get_is_male(const Animal* animal) {
    if (animal && animal->animal_type == ANIMAL_LION && animal->specific_data) {
        LionData* lion_data = (LionData*)animal->specific_data;
        return lion_data->is_male;
    }
    return false;
}

void lion_set_is_male(Animal* animal, bool is_male) {
    if (animal && animal->animal_type == ANIMAL_LION && animal->specific_data) {
        LionData* lion_data = (LionData*)animal->specific_data;
        lion_data->is_male = is_male;
    }
}