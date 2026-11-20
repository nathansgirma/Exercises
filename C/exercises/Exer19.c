#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 40

typedef struct menu_item_ {
    char name[50];
    double price;
} menu_item;

int compare_name(const void *a, const void *b);
int compare_price(const void *a, const void *b);

int main(void)
{
    menu_item menu[MAX_ITEMS];
    char filename[100];
    char line[200];
    FILE *file;
    int count = 0;
    int choice = 0;
    int i;

    printf("Enter filename: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0';

    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return 1;
    }

    while (count < MAX_ITEMS && fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "%49[^;];%lf", menu[count].name, &menu[count].price) == 2) {
            count++;
        }
    }

    fclose(file);

    while (choice != 1 && choice != 2) {
        printf("Sort by 1) price or 2) name: ");
        fgets(line, sizeof(line), stdin);
        if (sscanf(line, "%d", &choice) != 1) {
            choice = 0;
        }
    }

    if (choice == 1) {
        qsort(menu, count, sizeof(menu_item), compare_price);
    } else {
        qsort(menu, count, sizeof(menu_item), compare_name);
    }

    for (i = 0; i < count; i++) {
        printf("%8.2f %s\n", menu[i].price, menu[i].name);
    }

    return 0;
}

int compare_name(const void *a, const void *b)
{
    const menu_item *first = a;
    const menu_item *second = b;

    return strcmp(first->name, second->name);
}

int compare_price(const void *a, const void *b)
{
    const menu_item *first = a;
    const menu_item *second = b;

    if (first->price < second->price) {
        return -1;
    }
    if (first->price > second->price) {
        return 1;
    }
    return 0;
}