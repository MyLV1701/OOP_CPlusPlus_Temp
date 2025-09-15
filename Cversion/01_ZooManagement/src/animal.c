#include "../include/animal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Animal* animal_create_base(const char* name, int age, const char* type, const char* species, AnimalType animal_type) {
    Animal* animal = malloc(sizeof(Animal));
    if (!animal) {
        return NULL;
    }

    strncpy(animal->name, name, MAX_NAME_LENGTH - 1);
    animal->name[MAX_NAME_LENGTH - 1] = '\0';

    animal->age = age;

    strncpy(animal->type, type, MAX_TYPE_LENGTH - 1);
    animal->type[MAX_TYPE_LENGTH - 1] = '\0';

    strncpy(animal->species, species, MAX_SPECIES_LENGTH - 1);
    animal->species[MAX_SPECIES_LENGTH - 1] = '\0';

    animal->animal_type = animal_type;
    animal->vtable = NULL;
    animal->specific_data = NULL;

    return animal;
}

void animal_destroy(Animal* animal) {
    if (animal) {
        if (animal->vtable && animal->vtable->destroy) {
            animal->vtable->destroy(animal);
        }
        if (animal->specific_data) {
            free(animal->specific_data);
        }
        free(animal);
    }
}

const char* animal_get_name(const Animal* animal) {
    return animal ? animal->name : "";
}

int animal_get_age(const Animal* animal) {
    return animal ? animal->age : 0;
}

const char* animal_get_type(const Animal* animal) {
    return animal ? animal->type : "";
}

const char* animal_get_species(const Animal* animal) {
    return animal ? animal->species : "";
}

AnimalType animal_get_animal_type(const Animal* animal) {
    return animal ? animal->animal_type : ANIMAL_DOG;
}

void animal_set_name(Animal* animal, const char* name) {
    if (animal && name) {
        strncpy(animal->name, name, MAX_NAME_LENGTH - 1);
        animal->name[MAX_NAME_LENGTH - 1] = '\0';
    }
}

void animal_set_age(Animal* animal, int age) {
    if (animal) {
        animal->age = age;
    }
}

void animal_make_sound(const Animal* animal) {
    if (animal && animal->vtable && animal->vtable->make_sound) {
        animal->vtable->make_sound(animal);
    }
}

void animal_display_info(const Animal* animal) {
    if (animal && animal->vtable && animal->vtable->display_info) {
        animal->vtable->display_info(animal);
    } else if (animal) {
        printf("Name: %s, Age: %d, Type: %s, Species: %s\n",
               animal->name, animal->age, animal->type, animal->species);
    }
}

char* animal_get_file_string(const Animal* animal) {
    if (animal && animal->vtable && animal->vtable->get_file_string) {
        return animal->vtable->get_file_string(animal);
    }
    return NULL;
}