#include <stdio.h>

int main(void)
{
    char filename[100];
    FILE *file;
    int number;
    int count = 0;
    int lowest = 0;
    int highest = 0;

    printf("Enter filename: ");
    scanf("%99s", filename);

    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return 1;
    }

    while (fscanf(file, "%d", &number) == 1) {
        if (count == 0) {
            lowest = number;
            highest = number;
        }
        if (number < lowest) {
            lowest = number;
        }
        if (number > highest) {
            highest = number;
        }
        count++;
    }

    fclose(file);

    printf("Count: %d\n", count);
    if (count > 0) {
        printf("Lowest: %d\n", lowest);
        printf("Highest: %d\n", highest);
    }

    return 0;
}

/*Open num13.txt*/