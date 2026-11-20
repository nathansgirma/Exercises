#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int find_first(const unsigned int *array, unsigned int what);

int main(void)
{
    unsigned int numbers[20];
    unsigned int search;
    int index;
    int i;

    srand(time(NULL));

    for (i = 0; i < 19; i++) {
        numbers[i] = rand() % 20 + 1;
    }
    numbers[19] = 0;

    for (i = 0; i < 20; i++) {
        printf("%u\n", numbers[i]);
    }

    printf("Enter number to search for or 0 to stop: ");
    scanf("%u", &search);

    while (search != 0) {
        index = find_first(numbers, search);

        if (index == -1) {
            printf("not found\n");
        } else {
            printf("Found at index %d\n", index);
        }

        printf("Enter number to search for or 0 to stop: ");
        scanf("%u", &search);
    }

    return 0;
}

int find_first(const unsigned int *array, unsigned int what)
{
    int i = 0;

    while (array[i] != 0) {
        if (array[i] == what) {
            return i;
        }
        i++;
    }

    return -1;
}