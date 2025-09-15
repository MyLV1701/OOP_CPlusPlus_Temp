#ifndef BIRD_H
#define BIRD_H

#include "animal.h"
#include <stdbool.h>

typedef struct {
    bool can_fly;
    double wingspan;
} BirdData;

Animal* bird_create(const char* name, int age, const char* species, bool can_fly, double wingspan);
void bird_make_sound(const Animal* animal);
void bird_display_info(const Animal* animal);
char* bird_get_file_string(const Animal* animal);
void bird_destroy(Animal* animal);

bool bird_get_can_fly(const Animal* animal);
double bird_get_wingspan(const Animal* animal);
void bird_set_can_fly(Animal* animal, bool can_fly);
void bird_set_wingspan(Animal* animal, double wingspan);

#endif