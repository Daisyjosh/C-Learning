
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

#define BUFFER_SIZE 100

int parseNumber(char *str, int min, int max, int *result) {
    char *endptr;
    long num;

    if (*str == '\0')
        return 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }

    errno = 0;
    num = strtol(str, &endptr, 10);

    if (str == endptr || *endptr != '\0' || errno == ERANGE)
        return 0;

    if (num < min || num > max)
        return 0;

    *result = (int)num;
    return 1;
}

int main(void) {
    char buffer[BUFFER_SIZE];

    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            break;

        if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Error: Invalid input.\n");
            continue;
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        char *command = strtok(buffer, " \t");
        char *arg1 = strtok(NULL, " \t");
        char *arg2 = strtok(NULL, " \t");
        char *extra = strtok(NULL, " \t");

        if (command == NULL)
            continue;

        int key, value;

        if (strcmp(command, "PUT") == 0) {
            if (arg1 == NULL || arg2 == NULL || extra != NULL ||
                !parseNumber(arg1, 1, 100000, &key) ||
                !parseNumber(arg2, 0, 1000000, &value)) {
                printf("Error: Invalid input.\n");
                continue;
            }
        }
        else if (strcmp(command, "GET") == 0 || strcmp(command, "DEL") == 0) {
            if (arg1 == NULL || arg2 != NULL || extra != NULL ||
                !parseNumber(arg1, 1, 100000, &key)) {
                printf("Error: Invalid input.\n");
                continue;
            }
        }
        else if (strcmp(command, "SHOW") == 0 ||
                 strcmp(command, "UNDO") == 0 ||
                 strcmp(command, "EXIT") == 0) {
            if (arg1 != NULL || arg2 != NULL || extra != NULL) {
                printf("Error: Invalid input.\n");
                continue;
            }
        }
        else {
            printf("Error: Invalid input.\n");
            continue;
        }

        if (strcmp(command, "EXIT") == 0)
            break;

        printf("Valid command: %s\n", command);

        if (strcmp(command, "PUT") == 0)
            printf("Key: %d, Value: %d\n", key, value);
        else if (strcmp(command, "GET") == 0 || strcmp(command, "DEL") == 0)
            printf("Key: %d\n", key);
    }

    return 0;
}
