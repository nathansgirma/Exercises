#include <stdio.h>
#include <string.h>

int replace_char(char *str, const char *repl);

int main(void)
{
    char text[80];
    char repl[20];
    int count;
    int length;

    printf("Enter a string: ");
    fgets(text, sizeof(text), stdin);
    length = strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    }

    printf("Enter two characters (find and replace): ");
    fgets(repl, sizeof(repl), stdin);
    length = strlen(repl);
    if (length > 0 && repl[length - 1] == '\n') {
        repl[length - 1] = '\0';
    }

    count = replace_char(text, repl);

    if (count > 0) {
        printf("Replaced %d characters\n", count);
        printf("%s\n", text);
    } else {
        printf("String was not modified\n");
    }

    return 0;
}

int replace_char(char *str, const char *repl)
{
    int i;
    int count = 0;

    if (strlen(repl) != 2) {
        return 0;
    }

    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == repl[0]) {
            str[i] = repl[1];
            count++;
        }
    }

    return count;
}