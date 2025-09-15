#include "../include/bird.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const AnimalVTable bird_vtable = {
    .make_sound = bird_make_sound,
    .display_info = bird_display_info,
    .get_file_string = bird_get_file_string,
    .destroy = bird_destroy
};

Animal* bird_create(const char* name, int age, const char* species, bool can_fly, double wingspan) {
    Animal* animal = animal_create_base(name, age, "Bird", species, ANIMAL_BIRD);
    if (!animal) {
        return NULL;
    }

    BirdData* bird_data = malloc(sizeof(BirdData));
    if (!bird_data) {
        free(animal);
        return NULL;
    }

    bird_data->can_fly = can_fly;
    bird_data->wingspan = wingspan;

    animal->specific_data = bird_data;
    animal->vtable = &bird_vtable;

    return animal;
}

void bird_make_sound(const Animal* animal) {
    printf("Tweet! Tweet!\n");
}

void bird_display_info(const Animal* animal) {
    if (!animal || animal->animal_type != ANIMAL_BIRD) {
        return;
    }

    BirdData* bird_data = (BirdData*)animal->specific_data;
    printf("Bird - Name: %s, Age: %d, Species: %s, Can Fly: %s, Wingspan: %.1f cm\n",
           animal->name, animal->age, animal->species,
           (bird_data && bird_data->can_fly) ? "Yes" : "No",
           bird_data ? bird_data->wingspan : 0.0);
}

char* bird_get_file_string(const Animal* animal) {
    if (!animal || animal->animal_type != ANIMAL_BIRD) {
        return NULL;
    }

    BirdData* bird_data = (BirdData*)animal->specific_data;
    char* result = malloc(256);
    if (result) {
        snprintf(result, 256, "Bird,%s,%d,%s,%s,%.1f",
                animal->name, animal->age, animal->species,
                (bird_data && bird_data->can_fly) ? "CanFly" : "CannotFly",
                bird_data ? bird_data->wingspan : 0.0);
    }
    return result;
}

void bird_destroy(Animal* animal) {
    // Specific cleanup for bird, base animal cleanup handled by animal_destroy
}

bool bird_get_can_fly(const Animal* animal) {
    if (animal && animal->animal_type == ANIMAL_BIRD && animal->specific_data) {
        BirdData* bird_data = (BirdData*)animal->specific_data;
        return bird_data->can_fly;
    }
    return false;
}

double bird_get_wingspan(const Animal* animal) {
    if (animal && animal->animal_type == ANIMAL_BIRD && animal->specific_data) {
        BirdData* bird_data = (BirdData*)animal->specific_data;
        return bird_data->wingspan;
    }
    return 0.0;
}

void bird_set_can_fly(Animal* animal, bool can_fly) {
    if (animal && animal->animal_type == ANIMAL_BIRD && animal->specific_data) {
        BirdData* bird_data = (BirdData*)animal->specific_data;
        bird_data->can_fly = can_fly;
    }
}

void bird_set_wingspan(Animal* animal, double wingspan) {
    if (animal && animal->animal_type == ANIMAL_BIRD && animal->specific_data) {
        BirdData* bird_data = (BirdData*)animal->specific_data;
        bird_data->wingspan = wingspan;
    }
}