#include <stdio.h>

int main() {
    int num_students;

    printf("How many students: ");
    scanf("%d", &num_students);

    int grades[num_students];

    for (int i = 0; i < num_students; i++) {
        grades[i] = -1;
    }

    while (1) {
        int student_num;
        printf("Enter student number (1-%d) or 0 to stop: ", num_students);
        scanf("%d", &student_num);

        if (student_num == 0) {
            break;
        }

        if (student_num < 1 || student_num > num_students) {
            printf("Invalid student number!\n");
            continue;
        }

        int grade;
        printf("Enter grade (0-5) for student %d or -1 to cancel: ", student_num);
        scanf("%d", &grade);

        if (grade != -1 && (grade < 0 || grade > 5)) {
            printf("Invalid grade!\n");
            continue;
        }

        grades[student_num - 1] = grade;
    }

    printf("\nStudent | Grade\n");
    for (int i = 0; i < num_students; i++) {
        if (grades[i] == -1) {
            printf("%-8d| N/A\n", i + 1);
        } else {
            printf("%-8d| %d\n", i + 1, grades[i]);
        }
    }

    return 0;
}