#ifndef CAT_H
#define CAT_H

#include "animal.h"
#include <stdbool.h>

typedef struct {
    bool is_indoor;
} CatData;

Animal* cat_create(const char* name, int age, bool is_indoor);
void cat_make_sound(const Animal* animal);
void cat_display_info(const Animal* animal);
char* cat_get_file_string(const Animal* animal);
void cat_destroy(Animal* animal);

bool cat_get_is_indoor(const Animal* animal);
void cat_set_is_indoor(Animal* animal, bool is_indoor);

#endif