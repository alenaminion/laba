#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "museum.h"

void init_db(database* db) {
	db->size = 0;
	db->max_size = 5;
	db->data = (exhibit*)malloc(db->max_size * sizeof(exhibit));
}

void free_db(database* db) {
	free(db->data);
}

void add_exhibit(database* db, exhibit item) {
	if (db->size >= db->max_size) {
        	db->max_size *= 2;
        	db->data = (exhibit*)realloc(db->data, db->max_size * sizeof(exhibit));
	}
	db->data[db->size] = item;
	db->size++;
}

void delete_exhibit(database* db, int index) {
	for (int i = index; i < db->size - 1; i++) {
		db->data[i] = db->data[i + 1];
    	}
    	db->size--;
    	printf("удалено\n");
}

void print_exhibits(database* db) {
    	if (db->size == 0) {
        	printf("база пуста\n");
        return;
    	}
    	for (int i = 0; i < db->size; i++) {
        	printf("[%d] id: %d | название: %s | автор: %s | цена: %.2f\n",
			i, db->data[i].id, db->data[i].name, db->data[i].author, db->data[i].price);
    	}
}

void search_exhibits(database* db) {
	char search_author[100];
	float search_price;
    	printf("введите автора: ");
    	scanf(" %99[^\n]", search_author);
    	printf("введите макс. цену: ");
    	scanf("%f", &search_price);
    	for (int i = 0; i < db->size; i++) {
        	if (strcmp(db->data[i].author, search_author) == 0 && db->data[i].price <= search_price) {
            		printf("найдено: [%d] id: %d | %s | %s | %.2f\n",
                   		i, db->data[i].id, db->data[i].name, db->data[i].author, db->data[i].price);
        		}
    		}
}

void edit_exhibit(database* db, int index) {
	printf("новое название (было %s): ", db->data[index].name);
    	scanf(" %99[^\n]", db->data[index].name);
    	printf("новый автор (было %s): ", db->data[index].author);
    	scanf(" %99[^\n]", db->data[index].author);
    	printf("новая цена (было %.2f): ", db->data[index].price);
    	scanf("%f", &db->data[index].price);
    	printf("обновлено\n");
}

void save_to_file(database* db) {
    	FILE* f = fopen("museum_db.txt", "w");
    	for (int i = 0; i < db->size; i++) {
        	fprintf(f, "%d|%s|%s|%.2f\n", db->data[i].id, db->data[i].name, db->data[i].author, db->data[i].price);
    	}
    	fclose(f);
}

void load_from_file(database* db) {
    	FILE* f = fopen("museum_db.txt", "r");
    	if (!f) return;

   	 exhibit temp;
    	while (fscanf(f, "%d|%99[^|]|%99[^|]|%f\n", &temp.id, temp.name, temp.author, &temp.price) == 4) {
        	add_exhibit(db, temp);
    	}
    	fclose(f);
}
