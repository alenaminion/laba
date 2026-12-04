#include <stdio.h>
#include "museum.h"

int main() {
	database db;
 	init_db(&db);
	load_from_file(&db);

 		int choice;
 			while (1) {
  				printf("\n1. показать\n2. добавить\n3. удалить\n4. редактировать\n5. поиск\n0. выход\nвыбор: ");
  				if (scanf("%d", &choice) != 1) {
   					printf("ошибка ввода\n");
   					while(getchar() != '\n');
   					continue;
  			}

  			if (choice == 1) {
   				print_exhibits(&db);
  			}
  			else if (choice == 2) {
   				exhibit new_item;
   				printf("id: "); scanf("%d", &new_item.id);
   				printf("название: "); scanf(" %99[^\n]", new_item.name);
   				printf("автор: "); scanf(" %99[^\n]", new_item.author);
   				printf("цена: "); scanf("%f", &new_item.price);
   				add_exhibit(&db, new_item);
   				printf("добавлено\n");
  			}
  			else if (choice == 3) {
   				print_exhibits(&db);
   				int index;
   				printf("индекс: ");
   				scanf("%d", &index);
   				delete_exhibit(&db, index);
  			}
  			else if (choice == 4) {
   				print_exhibits(&db);
   				int index;
   				printf("индекс: ");
   				scanf("%d", &index);
   				edit_exhibit(&db, index);
  			}
  			else if (choice == 5) {
   				search_exhibits(&db);
  			}
  			else if (choice == 0) {
   				save_to_file(&db);
   				free_db(&db);
   				break;
  			}
 		}
return 0;
}
