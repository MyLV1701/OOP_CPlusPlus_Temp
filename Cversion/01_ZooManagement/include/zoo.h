#ifndef ZOO_H
#define ZOO_H

#include "animal.h"
#include "dog.h"
#include "cat.h"
#include "lion.h"
#include "bird.h"

#define MAX_ANIMALS 100

typedef struct {
    Animal* animals[MAX_ANIMALS];
    int animal_count;
} Zoo;

Zoo* zoo_create();
void zoo_destroy(Zoo* zoo);

void zoo_add_animal(Zoo* zoo, Animal* animal);
int zoo_remove_animal(Zoo* zoo, const char* name);
void zoo_display_all_animals(const Zoo* zoo);
void zoo_display_animal_sounds(const Zoo* zoo);

int zoo_search_by_name(const Zoo* zoo, const char* name, Animal** results, int max_results);
int zoo_search_by_type(const Zoo* zoo, const char* type, Animal** results, int max_results);
int zoo_search_by_species(const Zoo* zoo, const char* species, Animal** results, int max_results);

void zoo_sort_by_name(Zoo* zoo);
void zoo_sort_by_age(Zoo* zoo);
void zoo_sort_by_type(Zoo* zoo);

void zoo_save_to_file(const Zoo* zoo, const char* filename);
void zoo_load_from_file(Zoo* zoo, const char* filename);

int zoo_get_animal_count(const Zoo* zoo);
int zoo_is_empty(const Zoo* zoo);

#endif