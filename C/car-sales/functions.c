#include <stdio.h>
#include <string.h>
#include "car.h"

#define MONTHS_IN_YEAR 12
#define FEBRUARY 2
#define DAYS_IN_YEAR 365
#define DAYS_IN_LEAP_YEAR 366
#define LEAP_STEP 4                     /* a leap year comes every 4 years */
#define SMALL_AMOUNT 0.005              /* a smaller amount is shown as 0.00 */

// Width of the columns in the report. The columns are 2 spaces apart. 
#define WIDTH_MILEAGE 8
#define WIDTH_DATE 10
#define WIDTH_MONEY 12
#define WIDTH_DAYS 6
#define COLUMN_GAP 2
#define COLUMN_COUNT 9
#define TABLE_WIDTH (2 * MAX_NAME_CHARS + WIDTH_MILEAGE + 2 * WIDTH_DATE + \
                     3 * WIDTH_MONEY + WIDTH_DAYS + (COLUMN_COUNT - 1) * COLUMN_GAP)

// The place of each value in a line of the file 
enum {
    FIELD_MAKE,
    FIELD_MODEL,
    FIELD_MILEAGE,
    FIELD_PURCHASE_DATE,
    FIELD_PURCHASE_PRICE,
    FIELD_SELLING_DATE,
    FIELD_SELLING_PRICE,
    FIELD_COUNT                         
};



// Check if this character a space, tab or new line? 
bool is_space_char(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

// Remove the spaces from the start and the end of the text 
void trim(char *text)
{
    int start = 0;
    int end = (int)strlen(text) - 1;
    int i;

    while (end >= 0 && is_space_char(text[end])) {
        end--;
    }
    while (start <= end && is_space_char(text[start])) {
        start++;
    }
    for (i = start; i <= end; i++) {
        text[i - start] = text[i];
    }
    text[end - start + 1] = '\0';
}

// A make or model has 1 to MAX_NAME_CHARS characters and no comma 
bool is_good_name(const char *text)
{
    int length = strlen(text);
    int i;
    bool ok = (length >= 1 && length <= MAX_NAME_CHARS);

    for (i = 0; ok && i < length; i++) {
        if (text[i] == ',') {
            ok = false;
        }
    }
    return ok;
}

// Change the text to a whole number from min to max. Returns false if the text is wrong. 
bool parse_whole_number(const char *text, int min, int max, int *number)
{
    int value;
    char extra;
    bool ok = false;

    // sscanf gives 1 only when the text is one number and nothing else 
    if (strlen(text) <= MAX_DIGITS && sscanf(text, "%d%c", &value, &extra) == 1) {
        if (value >= min && value <= max) {
            *number = value;
            ok = true;
        }
    }
    return ok;
}

// Change the text to a price. Returns false if the text is wrong. 
bool parse_money(const char *text, double *money)
{
    double value;
    char extra;
    bool ok = false;

    if (strlen(text) <= MAX_MONEY_LEN && sscanf(text, "%lf%c", &value, &extra) == 1) {
        if (value >= MIN_PRICE && value <= MAX_PRICE) {
            *money = value;
            ok = true;
        }
    }
    return ok;
}

// Is this a leap year? (This is right for the years 1970 to 2099) 
bool is_leap_year(int year)
{
    return year % LEAP_STEP == 0;
}

// How many days does this month have? 
int days_in_month(int year, int month)
{
    int days[MONTHS_IN_YEAR] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int result = days[month - 1];

    if (month == FEBRUARY && is_leap_year(year)) {
        result++;
    }
    return result;
}

// Is this a real date? For example 2023-02-30 is not. 
bool is_real_date(int year, int month, int day)
{
    bool ok = (year >= MIN_YEAR && year <= MAX_YEAR && month >= 1 && month <= MONTHS_IN_YEAR);

    if (ok) {
        ok = (day >= 1 && day <= days_in_month(year, month));
    }
    return ok;
}

// Change text like 2024-01-15 or 15.1.2024 to a date. Returns false if the text is wrong.
bool parse_date(const char *text, Date *date)
{
    int year = 0;
    int month = 0;
    int day = 0;
    char extra;
    bool ok = false;

    // If there is more text after the date, sscanf gives 4 and not 3
    if (strlen(text) <= MAX_DATE_LEN) {
        if (sscanf(text, "%d-%d-%d%c", &year, &month, &day, &extra) == 3) {
            ok = true;
        } else if (sscanf(text, "%d.%d.%d%c", &day, &month, &year, &extra) == 3) {
            ok = true;
        }
    }
    ok = ok && is_real_date(year, month, day);
    if (ok) {
        date->year = year;
        date->month = month;
        date->day = day;
    }
    return ok;
}

// Count the days from 1 January of MIN_YEAR to this date
int date_to_days(Date date)
{
    int days = 0;
    int year;
    int month;

    for (year = MIN_YEAR; year < date.year; year++) {
        if (is_leap_year(year)) {
            days += DAYS_IN_LEAP_YEAR;
        } else {
            days += DAYS_IN_YEAR;
        }
    }
    for (month = 1; month < date.month; month++) {
        days += days_in_month(date.year, month);
    }
    return days + date.day;
}

// Calculate the profit and the days to sell of a car
void calculate_car(Car *car)
{
    car->profit = car->selling_price - car->purchase_price;
    car->days_to_sell = date_to_days(car->selling_date) - date_to_days(car->purchase_date);
}

/*
 * Show the prompt and read one line. It asks again if the line is empty or too long.
 * It returns false if there is no more input.
 */
bool read_line(const char *prompt, char *text, int size)
{
    bool ok = true;
    bool done = false;
    int length;
    int c;

    while (!done) {
        printf("%s", prompt);
        if (fgets(text, size, stdin) == NULL) {
            ok = false;
            done = true;
        } else {
            length = strlen(text);
            if (length > 0 && text[length - 1] != '\n' && !feof(stdin)) {
                printf("The line is too long. Please try again.\n");
                c = getchar();                  
                while (c != '\n' && c != EOF) {
                    c = getchar();
                }
            } else {
                trim(text);
                if (text[0] == '\0') {
                    printf("You did not enter anything. Please try again.\n");
                } else {
                    done = true;
                }
            }
        }
    }
    return ok;
}

// Read a whole number from min to max. It asks again until the number is right.
bool read_number(const char *prompt, int min, int max, int *number)
{
    char text[LINE_LEN];
    bool ok = read_line(prompt, text, LINE_LEN);

    while (ok && !parse_whole_number(text, min, max, number)) {
        printf("Wrong value. Enter a whole number from %d to %d.\n", min, max);
        ok = read_line(prompt, text, LINE_LEN);
    }
    return ok;
}

// Read a make or model. It asks again until the text is right. 
bool read_name(const char *prompt, char *name)
{
    char text[LINE_LEN];
    bool ok = read_line(prompt, text, LINE_LEN);

    while (ok && !is_good_name(text)) {
        printf("Wrong value. Use 1 to %d characters and no comma.\n", MAX_NAME_CHARS);
        ok = read_line(prompt, text, LINE_LEN);
    }
    if (ok) {
        strcpy(name, text);
    }
    return ok;
}

// Read a price. It asks again until the price is right. 
bool read_money(const char *prompt, double *money)
{
    char text[LINE_LEN];
    bool ok = read_line(prompt, text, LINE_LEN);

    while (ok && !parse_money(text, money)) {
        printf("Wrong value. Enter a price from %.2f to %.2f, like 8500.50\n", MIN_PRICE, MAX_PRICE);
        ok = read_line(prompt, text, LINE_LEN);
    }
    return ok;
}

// Read a date. It asks again until the date is right.
bool read_date(const char *prompt, Date *date)
{
    char text[LINE_LEN];
    bool ok = read_line(prompt, text, LINE_LEN);

    while (ok && !parse_date(text, date)) {
        printf("Wrong date. Use year-month-day, like 2024-01-15 (years %d to %d).\n",
               MIN_YEAR, MAX_YEAR);
        ok = read_line(prompt, text, LINE_LEN);
    }
    return ok;
}

// Ask for all the information of one car. Returns false if there is no more input.
bool read_car(Car *car)
{
    bool ok;
    bool done = false;

    ok = read_name("Make: ", car->make);
    if (ok) {
        ok = read_name("Model: ", car->model);
    }
    if (ok) {
        ok = read_number("Mileage (km): ", MIN_MILEAGE, MAX_MILEAGE, &car->mileage);
    }
    if (ok) {
        ok = read_date("Purchase date (YYYY-MM-DD): ", &car->purchase_date);
    }
    if (ok) {
        ok = read_money("Purchase price (" CURRENCY "): ", &car->purchase_price);
    }

    // A car cannot be sold before it was bought
    while (ok && !done) {
        ok = read_date("Selling date (YYYY-MM-DD): ", &car->selling_date);
        if (ok && date_to_days(car->selling_date) >= date_to_days(car->purchase_date)) {
            done = true;
        } else if (ok) {
            printf("The selling date cannot be before the purchase date.\n");
        }
    }
    if (ok) {
        ok = read_money("Selling price (" CURRENCY "): ", &car->selling_price);
    }
    if (ok) {
        calculate_car(car);
    }
    return ok;
}


// Cut a line at the commas. The values go to fields. Returns how many values the line has. 
int split_line(const char *line, char fields[][LINE_LEN], int max_fields)
{
    int count = 0;
    int pos = 0;
    int i;

    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == ',') {
            if (count < max_fields) {
                fields[count][pos] = '\0';
            }
            count++;
            pos = 0;
        } else if (count < max_fields) {
            fields[count][pos] = line[i];
            pos++;
        }
    }
    if (count < max_fields) {
        fields[count][pos] = '\0';
    }
    return count + 1;
}

bool is_header(const char *line)
{
    return (line[0] == 'M' || line[0] == 'm') && line[1] == 'a' && line[2] == 'k' && line[3] == 'e'
           && (line[4] == ',' || line[4] == ' ');
}

// Change one line of the file to a car. Returns NULL if the line is good, or the problem. 
const char *parse_car_line(const char *line, Car *car)
{
    char fields[FIELD_COUNT][LINE_LEN];
    const char *problem = NULL;
    int i;

    if (split_line(line, fields, FIELD_COUNT) != FIELD_COUNT) {
        problem = "the line must have 7 values with commas between them";
    } else {
        for (i = 0; i < FIELD_COUNT; i++) {
            trim(fields[i]);
        }
        if (!is_good_name(fields[FIELD_MAKE])) {
            problem = "the make is empty, too long or has a comma";
        } else if (!is_good_name(fields[FIELD_MODEL])) {
            problem = "the model is empty, too long or has a comma";
        } else if (!parse_whole_number(fields[FIELD_MILEAGE], MIN_MILEAGE, MAX_MILEAGE,
                                       &car->mileage)) {
            problem = "the mileage is missing or not a right number";
        } else if (!parse_date(fields[FIELD_PURCHASE_DATE], &car->purchase_date)) {
            problem = "the purchase date is missing or not a right date";
        } else if (!parse_money(fields[FIELD_PURCHASE_PRICE], &car->purchase_price)) {
            problem = "the purchase price is missing or not a right price";
        } else if (!parse_date(fields[FIELD_SELLING_DATE], &car->selling_date)) {
            problem = "the selling date is missing or not a right date";
        } else if (!parse_money(fields[FIELD_SELLING_PRICE], &car->selling_price)) {
            problem = "the selling price is missing or not a right price";
        } else if (date_to_days(car->selling_date) < date_to_days(car->purchase_date)) {
            problem = "the selling date is before the purchase date";
        } else {
            strcpy(car->make, fields[FIELD_MAKE]);
            strcpy(car->model, fields[FIELD_MODEL]);
            calculate_car(car);
        }
    }
    return problem;
}

// Read all the cars from the file. A wrong line is skipped and the program says why. 
void load_cars(const char *file_name, Car cars[], int *count)
{
    FILE *file;
    char line[LINE_LEN];
    const char *problem;
    int line_number = 0;
    int skipped = 0;
    int length;
    int c;
    bool first_row = true;
    bool is_car_line;
    bool too_many = false;

    *count = 0;
    file = fopen(file_name, "r");
    if (file == NULL) {
        printf("The file %s was not found. The list is empty.\n", file_name);
        printf("The file will be made when you add a car.\n");
    } else {
        while (!too_many && fgets(line, LINE_LEN, file) != NULL) {
            line_number++;
            length = strlen(line);
            if (length > 0 && line[length - 1] != '\n' && !feof(file)) {
                printf("Line %d skipped: the line is too long.\n", line_number);
                skipped++;
                c = getc(file);                
                while (c != '\n' && c != EOF) {
                    c = getc(file);
                }
            } else {
                trim(line);
                is_car_line = (line[0] != '\0') && !(first_row && is_header(line));
                if (line[0] != '\0') {
                    first_row = false;
                }
                if (is_car_line && *count >= MAX_CARS) {
                    printf("Line %d: too many cars in the file. Only the first %d are used.\n",
                           line_number, MAX_CARS);
                    too_many = true;
                } else if (is_car_line) {
                    problem = parse_car_line(line, &cars[*count]);
                    if (problem == NULL) {
                        (*count)++;
                    } else {
                        printf("Line %d skipped: %s.\n", line_number, problem);
                        skipped++;
                    }
                }
            }
        }
        fclose(file);
        printf("Read %d car(s) from %s", *count, file_name);
        if (skipped > 0) {
            printf(" (%d line(s) skipped)", skipped);
        }
        printf(".\n");
    }
}

// Find the last character in the file. Returns '\0' if the file is empty or missing. 
char last_char_of_file(const char *file_name)
{
    FILE *file = fopen(file_name, "r");
    char last = '\0';
    int c;

    if (file != NULL) {
        c = getc(file);
        while (c != EOF) {
            last = c;
            c = getc(file);
        }
        fclose(file);
    }
    return last;
}

// Add one car to the end of the file. Returns false if the file cannot be written. 
bool save_car(const char *file_name, Car car)
{
    char last = last_char_of_file(file_name);
    FILE *file = fopen(file_name, "a");
    bool ok = false;

    if (file != NULL) {
        if (last != '\0' && last != '\n') {
            fprintf(file, "\n");                
        }
        fprintf(file, "%s,%s,%d,%04d-%02d-%02d,%.2f,%04d-%02d-%02d,%.2f\n",
                car.make, car.model, car.mileage,
                car.purchase_date.year, car.purchase_date.month, car.purchase_date.day,
                car.purchase_price,
                car.selling_date.year, car.selling_date.month, car.selling_date.day,
                car.selling_price);
        fclose(file);
        ok = true;
    }
    return ok;
}

// Put the cars in order (bubble sort). Two cars change places if they are in the wrong order. 
void sort_cars(Car cars[], int count, int sort_by)
{
    Car temp;
    bool wrong_order;
    int round;
    int i;

    for (round = 0; round < count - 1; round++) {
        for (i = 0; i < count - 1 - round; i++) {
            if (sort_by == SORT_BY_PROFIT) {
                wrong_order = (cars[i].profit < cars[i + 1].profit);            /* biggest profit first */
            } else {
                wrong_order = (cars[i].days_to_sell > cars[i + 1].days_to_sell); /* fewest days first */
            }
            if (wrong_order) {
                temp = cars[i];
                cars[i] = cars[i + 1];
                cars[i + 1] = temp;
            }
        }
    }
}

// Print a line of dashes
void print_line(int length)
{
    int i;

    for (i = 0; i < length; i++) {
        putchar('-');
    }
    putchar('\n');
}

// Print the names of the columns. The * in printf means: the width is the next number. */
void print_table_header(void)
{
    print_line(TABLE_WIDTH);
    printf("%-*s  %-*s  %*s  %-*s  %*s  %-*s  %*s  %*s  %*s\n",
           MAX_NAME_CHARS, "Make", MAX_NAME_CHARS, "Model", WIDTH_MILEAGE, "Mileage",
           WIDTH_DATE, "Bought", WIDTH_MONEY, "Buy price",
           WIDTH_DATE, "Sold", WIDTH_MONEY, "Sell price",
           WIDTH_MONEY, "Profit", WIDTH_DAYS, "Days");
    print_line(TABLE_WIDTH);
}

// Print one car in one row
void print_car_row(Car car)
{
    printf("%-*s  %-*s  %*d  %04d-%02d-%02d  %*.2f  %04d-%02d-%02d  %*.2f  %*.2f  %*d\n",
           MAX_NAME_CHARS, car.make, MAX_NAME_CHARS, car.model, WIDTH_MILEAGE, car.mileage,
           car.purchase_date.year, car.purchase_date.month, car.purchase_date.day,
           WIDTH_MONEY, car.purchase_price,
           car.selling_date.year, car.selling_date.month, car.selling_date.day,
           WIDTH_MONEY, car.selling_price, WIDTH_MONEY, car.profit,
           WIDTH_DAYS, car.days_to_sell);
}

// Print a report. It starts with the total profit. 
void print_report(Car cars[], int count, int sort_by)
{
    double total = 0.0;
    int i;

    for (i = 0; i < count; i++) {
        total += cars[i].profit;
    }
    if (total > -SMALL_AMOUNT && total < SMALL_AMOUNT) {
        total = 0.0;                            
    }

    printf("\nTotal profit: %.2f %s\n", total, CURRENCY);
    if (sort_by == SORT_BY_PROFIT) {
        printf("Cars sorted by profit (highest first)\n\n");
    } else {
        printf("Cars sorted by selling time (fastest sale first)\n\n");
    }

    if (count == 0) {
        printf("There are no cars yet.\n");
    } else {
        sort_cars(cars, count, sort_by);
        print_table_header();
        for (i = 0; i < count; i++) {
            print_car_row(cars[i]);
        }
        print_line(TABLE_WIDTH);
    }
}