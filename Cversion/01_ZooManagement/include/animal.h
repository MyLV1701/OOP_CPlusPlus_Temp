#ifndef ANIMAL_H
#define ANIMAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_TYPE_LENGTH 50
#define MAX_SPECIES_LENGTH 50

typedef enum {
    ANIMAL_DOG,
    ANIMAL_CAT,
    ANIMAL_LION,
    ANIMAL_BIRD
} AnimalType;

typedef struct Animal Animal;

typedef struct {
    void (*make_sound)(const Animal* animal);
    void (*display_info)(const Animal* animal);
    char* (*get_file_string)(const Animal* animal);
    void (*destroy)(Animal* animal);
} AnimalVTable;

struct Animal {
    char name[MAX_NAME_LENGTH];
    int age;
    char type[MAX_TYPE_LENGTH];
    char species[MAX_SPECIES_LENGTH];
    AnimalType animal_type;
    const AnimalVTable* vtable;
    void* specific_data;
};

Animal* animal_create_base(const char* name, int age, const char* type, const char* species, AnimalType animal_type);
void animal_destroy(Animal* animal);

const char* animal_get_name(const Animal* animal);
int animal_get_age(const Animal* animal);
const char* animal_get_type(const Animal* animal);
const char* animal_get_species(const Animal* animal);
AnimalType animal_get_animal_type(const Animal* animal);

void animal_set_name(Animal* animal, const char* name);
void animal_set_age(Animal* animal, int age);

void animal_make_sound(const Animal* animal);
void animal_display_info(const Animal* animal);
char* animal_get_file_string(const Animal* animal);

#endif