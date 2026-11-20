#include <stdio.h>
#include "car.h"

#define MENU_ADD 1
#define MENU_PROFIT_REPORT 2
#define MENU_DAYS_REPORT 3
#define MENU_QUIT 4

// Print the menu 
void print_menu(void)
{
    printf("\n=== Car sales manager ===\n");
    printf("%d) Add a car\n", MENU_ADD);
    printf("%d) Report sorted by profit\n", MENU_PROFIT_REPORT);
    printf("%d) Report sorted by selling time\n", MENU_DAYS_REPORT);
    printf("%d) Quit\n", MENU_QUIT);
}

// Ask for a new car, save it in the file and add it to the list
void add_car(Car cars[], int *count)
{
    Car car;

    if (*count >= MAX_CARS) {
        printf("The list is full (maximum %d cars).\n", MAX_CARS);
    } else {
        printf("\nEnter the car information.\n");
        if (read_car(&car)) {
            if (save_car(FILE_NAME, car)) {
                cars[*count] = car;
                (*count)++;
                printf("Car added. Profit: %.2f %s, sold in %d day(s).\n",
                       car.profit, CURRENCY, car.days_to_sell);
            } else {
                printf("Error: could not save the car in %s.\n", FILE_NAME);
            }
        }
    }
}

int main(void)
{
    Car cars[MAX_CARS];
    int count = 0;
    int choice = 0;
    bool input_ok;

    load_cars(FILE_NAME, cars, &count);

    do {
        print_menu();
        input_ok = read_number("Choose an option: ", MENU_ADD, MENU_QUIT, &choice);
        if (input_ok) {
            if (choice == MENU_ADD) {
                add_car(cars, &count);
            } else if (choice == MENU_PROFIT_REPORT) {
                print_report(cars, count, SORT_BY_PROFIT);
            } else if (choice == MENU_DAYS_REPORT) {
                print_report(cars, count, SORT_BY_DAYS);
            }
        }
    } while (input_ok && choice != MENU_QUIT);

    printf("Goodbye!\n");
    return 0;
}