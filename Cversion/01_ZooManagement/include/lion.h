#ifndef LION_H
#define LION_H

#include "animal.h"
#include <stdbool.h>

typedef struct {
    bool is_male;
} LionData;

Animal* lion_create(const char* name, int age, bool is_male);
void lion_make_sound(const Animal* animal);
void lion_display_info(const Animal* animal);
char* lion_get_file_string(const Animal* animal);
void lion_destroy(Animal* animal);

bool lion_get_is_male(const Animal* animal);
void lion_set_is_male(Animal* animal, bool is_male);

#endif