#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    char line[100];
    int shift;
    int random_number;
    int result;

    srand(time(NULL));

    printf("Enter a number 0 - 15 or negative to stop: ");
    fgets(line, sizeof(line), stdin);
    sscanf(line, "%d", &shift);

    while (shift >= 0) {
        if (shift <= 15) {
            random_number = rand();
            printf("Random number: 0x%X\n", random_number);

            result = (random_number >> shift) & 0x3F;
            printf("Result: 0x%02X\n", result);
        } else {
            printf("Number must be 0 - 15\n");
        }

        printf("Enter a number 0 - 15 or negative to stop: ");
        fgets(line, sizeof(line), stdin);
        sscanf(line, "%d", &shift);
    }

    return 0;
}