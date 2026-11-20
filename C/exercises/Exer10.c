#include <stdio.h>
#include <string.h>

int main(void)
{
    char text[100];
    int length;
    int stop = 0;

    while (!stop) {
        printf("Enter a string: ");
        fgets(text, sizeof(text), stdin);

        length = strlen(text);
        if (length > 0 && text[length - 1] == '\n') {
            text[length - 1] = '\0';
            length--;
        }

        printf("Length: %d\n", length);

        if (strcmp(text, "stop") == 0) {
            stop = 1;
        }
    }

    return 0;
}