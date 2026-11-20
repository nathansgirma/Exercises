#include <stdio.h>

int read_range(int low, int high);

int main(void)
{
    int round;
    int user_roll;
    int my_roll;

    printf("Let's play!\n");

    for (round = 0; round < 3; round++) {
        printf("Roll a die and enter your result.\n");
        user_roll = read_range(1, 6);

        my_roll = user_roll + 1;
        if (my_roll > 6) {
            my_roll = 6;
        }

        if (my_roll == user_roll) {
            printf("I got %d. It is a tie!\n", my_roll);
        } else {
            printf("I got %d. I win!\n", my_roll);
        }
    }

    printf("Better luck next time. Bye!\n");

    return 0;
}

int read_range(int low, int high)
{
    int value;
    int ok;

    do {
        ok = 1;
        printf("Enter a number between %d and %d: ", low, high);

        if (scanf("%d", &value) != 1) {
            while (getchar() != '\n');
            printf("Invalid input\n");
            ok = 0;
        } else if (value < low || value > high) {
            printf("Number is out of range\n");
            ok = 0;
        }
    } while (!ok);

    return value;
}