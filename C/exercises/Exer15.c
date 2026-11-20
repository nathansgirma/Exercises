#include <stdio.h>

#define MAX_ITEMS 40

typedef struct menu_item_ {
    char name[50];
    double price;
} menu_item;

int main(void)
{
    menu_item menu[MAX_ITEMS];
    char filename[100];
    char line[200];
    FILE *file;
    int count = 0;
    int i;

    printf("Enter filename: ");
    scanf("%99s", filename);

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

    for (i = 0; i < count; i++) {
        printf("%8.2f %s\n", menu[i].price, menu[i].name);
    }

    return 0;
}

/*Open menu.txt*/