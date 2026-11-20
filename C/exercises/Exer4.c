#include <stdio.h>

int read_integer(void);

int main(void)
{
    int number;
    int sum = 0;
    int count = 0;
    double average;

    printf("Enter positive numbers or negative to stop: ");
    number = read_integer();

    while (number >= 0) {
        sum = sum + number;
        count++;
        printf("Enter a positive number or negative to stop: ");
        number = read_integer();
    }

    average = (double) sum / count;
    printf("You entered %d positive numbers. The average is: %.3f\n", count, average);

    return 0;
}

int read_integer(void)
{
    int value;

    while (scanf("%d", &value) != 1) {
        while (getchar() != '\n');
        printf("invalid input\n");
    }

    return value;
}