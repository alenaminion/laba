#include <stdio.h>

typedef struct exhibit {
    int id;
    char name[100];
    char author[100];
    float price;
    struct exhibit* next;
} exhibit;

typedef struct database {
    exhibit* first;
    exhibit* last;
    int n;
} database;

void init_db(database* db);
void free_db(database* db);
void add_exhibit(database* db, exhibit item);
void delete_exhibit(database* db, int index);
void search_exhibits(database* db);
void print_exhibits(database* db);
void edit_exhibit(database* db, int index);
void save_to_file(database* db);
void load_from_file(database* db);
exhibit* get_exhibit(database* db, int index);
