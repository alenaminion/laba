#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "museum.h"

void init_db(database* db) {
    db->first = NULL;
    db->last = NULL;
    db->n = 0;
}

void free_db(database* db) {
    exhibit* current = db->first;
    while (current) {
        exhibit* temp = current;
        current = current->next;
        free(temp);
    }
    db->first = NULL;
    db->last = NULL;
    db->n = 0;
}

void add_exhibit(database* db, exhibit item) {
    exhibit* new_node = (exhibit*)calloc(1, sizeof(exhibit));
    if (!new_node) {
        return;
    }
    *new_node = item;
    new_node->next = NULL;

    if (!db->first) {
        db->first = new_node;
        db->last = new_node;
    } else {
        db->last->next = new_node;
        db->last = new_node;
    }
    db->n++;
}

exhibit* get_exhibit(database* db, int index) {
    if (index < 0 || index >= db->n) {
        return NULL;
    }

    exhibit* current = db->first;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current;
}

void delete_exhibit(database* db, int index) {
    if (!db->first || index < 0 || index >= db->n) {
        return;
    }

    if (index == 0) {
        exhibit* temp = db->first;
        db->first = temp->next;
        if (db->last == temp) {
            db->last = NULL;
        }
        free(temp);
        db->n--;
        printf("удалено\n");
        return;
    }

    exhibit* prev = get_exhibit(db, index - 1);
    if (!prev) {
        return;
    }

    exhibit* current = prev->next;
    prev->next = current->next;
    if (current == db->last) {
        db->last = prev;
    }
    free(current);
    db->n--;
    printf("удалено\n");
}

void print_exhibits(database* db) {
    if (db->n == 0) {
        printf("база пуста\n");
        return;
    }
    int i = 0;
    exhibit* current = db->first;
    while (current) {
        printf("[%d] id: %d | название: %s | автор: %s | цена: %.2f\n",
               i, current->id, current->name, current->author, current->price);
        current = current->next;
        i++;
    }
}

void search_exhibits(database* db) {
    char search_author[100];
    float search_price;
    printf("введите автора: ");
    scanf(" %99[^\n]", search_author);
    printf("введите макс. цену: ");
    scanf("%f", &search_price);

    int found = 0;
    int i = 0;
    exhibit* current = db->first;
    while (current) {
        if (strcmp(current->author, search_author) == 0 && current->price <= search_price) {
            printf("найдено: [%d] id: %d | %s | %s | %.2f\n",
                   i, current->id, current->name, current->author, current->price);
            found = 1;
        }
        current = current->next;
        i++;
    }
    if (!found) {
        printf("не найдено\n");
    }
}

void edit_exhibit(database* db, int index) {
    exhibit* item = get_exhibit(db, index);
    if (!item) {
        printf("индекс вне диапазона\n");
        return;
    }

    printf("новое название (было %s): ", item->name);
    scanf(" %99[^\n]", item->name);
    printf("новый автор (было %s): ", item->author);
    scanf(" %99[^\n]", item->author);
    printf("новая цена (было %.2f): ", item->price);
    scanf("%f", &item->price);
    printf("обновлено\n");
}

void save_to_file(database* db) {
    FILE* f = fopen("museum_db.txt", "w");
    if (!f) {
        return;
    }
    exhibit* current = db->first;
    while (current) {
        fprintf(f, "%d|%s|%s|%.2f\n", current->id, current->name, current->author, current->price);
        current = current->next;
    }
    fclose(f);
}

void load_from_file(database* db) {
    FILE* f = fopen("museum_db.txt", "r");
    if (!f) {
        return;
    }

    exhibit temp;
    while (fscanf(f, "%d|%99[^|]|%99[^|]|%f\n", &temp.id, temp.name, temp.author, &temp.price) == 4) {
        temp.next = NULL;
        add_exhibit(db, temp);
    }
    fclose(f);
}
