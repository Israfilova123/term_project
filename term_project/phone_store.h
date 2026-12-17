#ifndef PHONE_STORE_H
#define PHONE_STORE_H

#include <stddef.h>

typedef enum {
    COND_NEW = 1,
    COND_REFURBISHED = 2,
    COND_USED = 3
} PhoneCondition;

typedef enum {
    SORT_BY_ID = 1,
    SORT_BY_BRAND,
    SORT_BY_MODEL,
    SORT_BY_SCREEN,
    SORT_BY_REFRESH,
    SORT_BY_PRICE,
    SORT_BY_STOCK,
    SORT_BY_CONDITION
} SortField;

typedef struct {
    float screen_inches;
    int refresh_hz;
} DisplaySpec;

typedef struct {
    int id;
    char brand[40];
    char model[50];
    DisplaySpec display;
    double price;
    int stock;
    PhoneCondition condition;
} Phone;

typedef struct {
    Phone *items;
    size_t count;
    size_t capacity;
} PhoneStore;

typedef struct {
    int use_id;
    int id;
    int use_brand;
    char brand[40];
    int use_model;
    char model[50];
    int use_min_screen;
    float min_screen;
    int use_min_refresh;
    int min_refresh;
    int use_max_price;
    double max_price;
    int use_min_stock;
    int min_stock;
    int use_condition;
    PhoneCondition condition;
} PhoneFilter;

void store_init(PhoneStore *store);
void store_free(PhoneStore *store);
int store_add(PhoneStore *store, Phone phone);
int store_find_index_by_id(const PhoneStore *store, int id);
int store_edit_by_id(PhoneStore *store, int id, Phone updated);
int store_delete_by_index(PhoneStore *store, size_t index);
void store_sort(PhoneStore *store, SortField field, int ascending);
size_t store_count(const PhoneStore *store);
int store_save_to_file(const PhoneStore *store, const char *filename);
int store_load_from_file(PhoneStore *store, const char *filename);
const char *condition_to_string(PhoneCondition cond);

#endif
