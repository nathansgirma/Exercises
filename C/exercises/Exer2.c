#include <stdio.h>

int main() {
    float salaries[12];
    float taxes[12];
    float tax_rate, income_limit, high_tax_rate;
    float total_income = 0.0;

    printf("Enter tax rate: ");
    scanf("%f", &tax_rate);
    printf("Enter income limit: ");
    scanf("%f", &income_limit);
    printf("Enter tax rate for income over the limit: ");
    scanf("%f", &high_tax_rate);

    for (int i = 0; i < 12; i++) {
        printf("Enter income for month %d: ", i + 1);
        scanf("%f", &salaries[i]);
    }

    for (int i = 0; i < 12; i++) {
        float salary = salaries[i];

        if (total_income + salary <= income_limit) {
            taxes[i] = salary * (tax_rate / 100.0);
        } else if (total_income < income_limit) {
            float under_limit = income_limit - total_income;
            float over_limit = salary - under_limit;
            taxes[i] = (under_limit * (tax_rate / 100.0)) + (over_limit * (high_tax_rate / 100.0));
        } else {
            taxes[i] = salary * (high_tax_rate / 100.0);
        }

        total_income += salary;
    }

    printf("\n%-5s %10s %10s\n", "month", "income", "tax");
    for (int i = 0; i < 12; i++) {
        printf("%-5d %10.2f %10.2f\n", i + 1, salaries[i], taxes[i]);
    }

    return 0;
}