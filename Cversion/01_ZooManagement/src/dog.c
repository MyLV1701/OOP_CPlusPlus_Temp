#include "../include/dog.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const AnimalVTable dog_vtable = {
    .make_sound = dog_make_sound,
    .display_info = dog_display_info,
    .get_file_string = dog_get_file_string,
    .destroy = dog_destroy
};

Animal* dog_create(const char* name, int age, const char* breed) {
    Animal* animal = animal_create_base(name, age, "Mammal", "Dog", ANIMAL_DOG);
    if (!animal) {
        return NULL;
    }

    DogData* dog_data = malloc(sizeof(DogData));
    if (!dog_data) {
        free(animal);
        return NULL;
    }

    strncpy(dog_data->breed, breed, MAX_BREED_LENGTH - 1);
    dog_data->breed[MAX_BREED_LENGTH - 1] = '\0';

    animal->specific_data = dog_data;
    animal->vtable = &dog_vtable;

    return animal;
}

void dog_make_sound(const Animal* animal) {
    printf("Woof! Woof!\n");
}

void dog_display_info(const Animal* animal) {
    if (!animal || animal->animal_type != ANIMAL_DOG) {
        return;
    }

    DogData* dog_data = (DogData*)animal->specific_data;
    printf("Dog - Name: %s, Age: %d, Breed: %s\n",
           animal->name, animal->age,
           dog_data ? dog_data->breed : "Unknown");
}

char* dog_get_file_string(const Animal* animal) {
    if (!animal || animal->animal_type != ANIMAL_DOG) {
        return NULL;
    }

    DogData* dog_data = (DogData*)animal->specific_data;
    char* result = malloc(256);
    if (result) {
        snprintf(result, 256, "Dog,%s,%d,%s",
                animal->name, animal->age,
                dog_data ? dog_data->breed : "Unknown");
    }
    return result;
}

void dog_destroy(Animal* animal) {
    // Specific cleanup for dog, base animal cleanup handled by animal_destroy
}

const char* dog_get_breed(const Animal* animal) {
    if (animal && animal->animal_type == ANIMAL_DOG && animal->specific_data) {
        DogData* dog_data = (DogData*)animal->specific_data;
        return dog_data->breed;
    }
    return "";
}

void dog_set_breed(Animal* animal, const char* breed) {
    if (animal && animal->animal_type == ANIMAL_DOG && animal->specific_data && breed) {
        DogData* dog_data = (DogData*)animal->specific_data;
        strncpy(dog_data->breed, breed, MAX_BREED_LENGTH - 1);
        dog_data->breed[MAX_BREED_LENGTH - 1] = '\0';
    }
}