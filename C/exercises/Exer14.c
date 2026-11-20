#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 82

int main(void)
{
    char lines[MAX_LINES][MAX_LENGTH];
    char filename[100];
    FILE *file;
    int count = 0;
    int i;
    int j;

    printf("Enter filename: ");
    scanf("%99s", filename);

    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return 1;
    }

    while (count < MAX_LINES && fgets(lines[count], MAX_LENGTH, file) != NULL) {
        count++;
    }

    fclose(file);

    for (i = 0; i < count; i++) {
        for (j = 0; lines[i][j] != '\0'; j++) {
            lines[i][j] = toupper(lines[i][j]);
        }
    }

    file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for writing\n", filename);
        return 1;
    }

    for (i = 0; i < count; i++) {
        fputs(lines[i], file);
    }

    fclose(file);

    return 0;
}

/*Open wrd14.txt*/