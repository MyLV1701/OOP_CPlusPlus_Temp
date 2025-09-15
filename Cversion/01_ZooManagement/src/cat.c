#include "../include/cat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const AnimalVTable cat_vtable = {
    .make_sound = cat_make_sound,
    .display_info = cat_display_info,
    .get_file_string = cat_get_file_string,
    .destroy = cat_destroy
};

Animal* cat_create(const char* name, int age, bool is_indoor) {
    Animal* animal = animal_create_base(name, age, "Mammal", "Cat", ANIMAL_CAT);
    if (!animal) {
        return NULL;
    }

    CatData* cat_data = malloc(sizeof(CatData));
    if (!cat_data) {
        free(animal);
        return NULL;
    }

    cat_data->is_indoor = is_indoor;

    animal->specific_data = cat_data;
    animal->vtable = &cat_vtable;

    return animal;
}

void cat_make_sound(const Animal* animal) {
    printf("Meow!\n");
}

void cat_display_info(const Animal* animal) {
    if (!animal || animal->animal_type != ANIMAL_CAT) {
        return;
    }

    CatData* cat_data = (CatData*)animal->specific_data;
    printf("Cat - Name: %s, Age: %d, Indoor: %s\n",
           animal->name, animal->age,
           (cat_data && cat_data->is_indoor) ? "Yes" : "No");
}

char* cat_get_file_string(const Animal* animal) {
    if (!animal || animal->animal_type != ANIMAL_CAT) {
        return NULL;
    }

    CatData* cat_data = (CatData*)animal->specific_data;
    char* result = malloc(256);
    if (result) {
        snprintf(result, 256, "Cat,%s,%d,%s",
                animal->name, animal->age,
                (cat_data && cat_data->is_indoor) ? "Indoor" : "Outdoor");
    }
    return result;
}

void cat_destroy(Animal* animal) {
    // Specific cleanup for cat, base animal cleanup handled by animal_destroy
}

bool cat_get_is_indoor(const Animal* animal) {
    if (animal && animal->animal_type == ANIMAL_CAT && animal->specific_data) {
        CatData* cat_data = (CatData*)animal->specific_data;
        return cat_data->is_indoor;
    }
    return false;
}

void cat_set_is_indoor(Animal* animal, bool is_indoor) {
    if (animal && animal->animal_type == ANIMAL_CAT && animal->specific_data) {
        CatData* cat_data = (CatData*)animal->specific_data;
        cat_data->is_indoor = is_indoor;
    }
}