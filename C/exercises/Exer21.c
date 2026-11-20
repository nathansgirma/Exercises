#include <stdio.h>
#include <string.h>

int main(void)
{
    char filename[100];
    char line[200];
    FILE *file;
    char *star;
    int checksum;
    int expected;
    int i;

    printf("Enter filename: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0';

    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        star = strchr(line, '*');

        if (line[0] == '$' && star != NULL) {
            checksum = 0;
            for (i = 1; &line[i] < star; i++) {
                checksum = checksum ^ line[i];
            }

            if (sscanf(star + 1, "%2x", &expected) == 1 && checksum == expected) {
                printf("[ OK ] %s\n", line);
            } else {
                printf("[FAIL] %s\n", line);
            }
        }
    }

    fclose(file);

    return 0;
}