#ifndef DOG_H
#define DOG_H

#include "animal.h"

#define MAX_BREED_LENGTH 50

typedef struct {
    char breed[MAX_BREED_LENGTH];
} DogData;

Animal* dog_create(const char* name, int age, const char* breed);
void dog_make_sound(const Animal* animal);
void dog_display_info(const Animal* animal);
char* dog_get_file_string(const Animal* animal);
void dog_destroy(Animal* animal);

const char* dog_get_breed(const Animal* animal);
void dog_set_breed(Animal* animal, const char* breed);

#endif