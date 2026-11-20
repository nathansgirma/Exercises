#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_menu(void);
int read_selection(void);
void roll_d6(void);
void roll_d10(void);

int main(void)
{
    int selection;

    srand(time(NULL));

    do {
        print_menu();
        selection = read_selection();

        switch (selection) {
        case 1:
            roll_d6();
            break;
        case 2:
            roll_d10();
            break;
        case 3:
            printf("Bye!\n");
            break;
        }
    } while (selection != 3);

    return 0;
}

void print_menu(void)
{
    printf("1) Roll D6\n");
    printf("2) Roll D10\n");
    printf("3) Quit\n");
}

int read_selection(void)
{
    int value;
    int ok;

    do {
        ok = 1;
        printf("Enter your selection: ");

        if (scanf("%d", &value) != 1) {
            while (getchar() != '\n');
            printf("Invalid input\n");
            ok = 0;
        } else if (value < 1 || value > 3) {
            printf("Invalid selection\n");
            ok = 0;
        }
    } while (!ok);

    return value;
}

void roll_d6(void)
{
    int number = rand() % 6 + 1;
    printf("%d\n", number);
}

void roll_d10(void)
{
    int number = rand() % 10 + 1;
    printf("%d\n", number);
}