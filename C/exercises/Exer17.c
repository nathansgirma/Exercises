#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

bool generate_password(char *password, int size, const char *word);
char random_char(void);

int main(void)
{
    char word[32];
    char password[100];

    srand(time(NULL));

    printf("Enter a word or stop to stop: ");
    fgets(word, sizeof(word), stdin);
    word[strcspn(word, "\n")] = '\0';

    while (strcmp(word, "stop") != 0) {
        if (generate_password(password, sizeof(password), word)) {
            printf("%s\n", password);
        } else {
            printf("Password does not fit\n");
        }

        printf("Enter a word or stop to stop: ");
        fgets(word, sizeof(word), stdin);
        word[strcspn(word, "\n")] = '\0';
    }

    return 0;
}

char random_char(void)
{
    return rand() % 94 + 33;
}

bool generate_password(char *password, int size, const char *word)
{
    int length = strlen(word);
    int i;

    if (length * 2 + 2 > size) {
        return false;
    }

    for (i = 0; i < length; i++) {
        password[i * 2] = random_char();
        password[i * 2 + 1] = word[i];
    }
    password[length * 2] = random_char();
    password[length * 2 + 1] = '\0';

    return true;
}