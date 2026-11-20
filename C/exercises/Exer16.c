#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int number;
    struct node *next;
} nnode;

int main(void)
{
    char line[100];
    int number;
    int stop = 0;
    nnode *head = NULL;
    nnode *tail = NULL;
    nnode *new_node;
    nnode *current;
    nnode *next;

    while (!stop) {
        printf("Enter a number or end to stop: ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        line[strcspn(line, "\n")] = '\0';

        if (strcmp(line, "end") == 0) {
            stop = 1;
        } else if (sscanf(line, "%d", &number) == 1) {
            new_node = malloc(sizeof(nnode));
            if (new_node == NULL) {
                printf("Out of memory\n");
                stop = 1;
            } else {
                new_node->number = number;
                new_node->next = NULL;
                if (head == NULL) {
                    head = new_node;
                } else {
                    tail->next = new_node;
                }
                tail = new_node;
            }
        } else {
            printf("Invalid input\n");
        }
    }

    printf("You entered:\n");
    current = head;
    while (current != NULL) {
        printf("%d\n", current->number);
        current = current->next;
    }

    current = head;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    return 0;
}