#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_numbers(const int *array, int count);

int main(void)
{
    int numbers[15];
    int i;

    srand(time(NULL));

    for (i = 0; i < 15; i++) {
        numbers[i] = rand() % 100;
    }

    print_numbers(numbers, 15);

    return 0;
}

void print_numbers(const int *array, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        printf("%8d\n", array[i]);
    }
}