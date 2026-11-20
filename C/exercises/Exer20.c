#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "debug.h"

int main(void)
{
    char line[100];
    int level = -1;
    int i;

    srand(time(NULL));

    while (level < 0 || level > 4) {
        printf("Enter debug level (0 - 4): ");
        fgets(line, sizeof(line), stdin);
        if (sscanf(line, "%d", &level) != 1) {
            level = -1;
        }
    }

    set_debug_level(level);

    for (i = 1; i <= 5; i++) {
        dprintf(rand() % 5, "This is message number %d\n", i);
    }

    return 0;
}
/*Please run using this command on the terminal:
gcc -Wall Exer20.c debug.c -o Exer20.exe
.\Exer20.exe

or

./ex20.exe

*/