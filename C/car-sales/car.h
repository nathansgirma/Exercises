#include <stdbool.h>

#define FILE_NAME "cars.csv"            /* the file where the cars are saved */
#define CURRENCY "EUR"

#define MAX_CARS 100                    /* the most cars the program can keep */
#define MAX_NAME_CHARS 15               /* the most letters in a make or model */
#define NAME_SIZE (MAX_NAME_CHARS + 1)  /* one more place for the end mark '\0' */
#define LINE_LEN 200                    /* the most characters in one line */

#define MAX_DIGITS 6                    /* the most digits in a whole number */
#define MIN_MILEAGE 0
#define MAX_MILEAGE 999999
#define MAX_MONEY_LEN 10                /* the most characters in a price, like 9999999.99 */
#define MIN_PRICE 0.0
#define MAX_PRICE 9999999.99
#define MIN_YEAR 1970                    /* years 1970 to 2099: a leap year is every 4 years */
#define MAX_YEAR 2099
#define MAX_DATE_LEN 10                 /* the most characters in a date, like 2024-01-15 */

#define SORT_BY_PROFIT 1
#define SORT_BY_DAYS 2

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    char make[NAME_SIZE];
    char model[NAME_SIZE];
    int mileage;
    Date purchase_date;
    double purchase_price;
    Date selling_date;
    double selling_price;
    double profit;                      /* selling price - purchase price */
    int days_to_sell;                   /* days from purchase date to selling date */
} Car;

// Read from the keyboard. They return false if there is no more input. 
bool read_number(const char *prompt, int min, int max, int *number);
bool read_car(Car *car);

// Read and write the file 
void load_cars(const char *file_name, Car cars[], int *count);
bool save_car(const char *file_name, Car car);

// Print a report
void print_report(Car cars[], int count, int sort_by);