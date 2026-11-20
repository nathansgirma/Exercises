#include <stdio.h>
#include <string.h>

int count_words(const char *str, const char *word);

int main(void)
{
    char text[100];
    char word[50];
    int length;
    int count;
    int stop = 0;

    while (!stop) {
        printf("Enter a string: ");
        fgets(text, sizeof(text), stdin);
        length = strlen(text);
        if (length > 0 && text[length - 1] == '\n') {
            text[length - 1] = '\0';
        }

        printf("Enter a word: ");
        fgets(word, sizeof(word), stdin);
        length = strlen(word);
        if (length > 0 && word[length - 1] == '\n') {
            word[length - 1] = '\0';
        }

        count = count_words(text, word);
        printf("Count: %d\n", count);

        if (strcmp(word, "stop") == 0) {
            stop = 1;
        }
    }

    return 0;
}

int count_words(const char *str, const char *word)
{
    int count = 0;
    const char *p = str;

    if (strlen(word) == 0) {
        return 0;
    }

    p = strstr(p, word);
    while (p != NULL) {
        count++;
        p = p + strlen(word);
        p = strstr(p, word);
    }

    return count;
}