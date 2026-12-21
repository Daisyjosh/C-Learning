
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

#define BUFFER_SIZE 100

int readInput(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL)
        return 0;

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return -1;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return 1;
}

int isDigitsOnly(char *str) {
    if (*str == '\0')
        return 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }

    return 1;
}

int parseInt(char *str, int *result) {
    char *endptr;
    long num;

    if (!isDigitsOnly(str))
        return 0;

    errno = 0;
    num = strtol(str, &endptr, 10);

    if (str == endptr || *endptr != '\0' || errno == ERANGE)
        return 0;

    if (num < INT_MIN || num > INT_MAX)
        return 0;

    *result = (int)num;
    return 1;
}

int isValidRange(int num, int min, int max) {
    return num >= min && num <= max;
}

int isValidKey(int key) {
    return isValidRange(key, 1, 100000);
}

int isValidValue(int value) {
    return isValidRange(value, 0, 1000000);
}

int isValidCommand(char *command) {
    return strcmp(command, "PUT") == 0 ||
           strcmp(command, "GET") == 0 ||
           strcmp(command, "DEL") == 0 ||
           strcmp(command, "SHOW") == 0 ||
           strcmp(command, "UNDO") == 0 ||
           strcmp(command, "EXIT") == 0;
}

int isValidTokenCount(char *command, int count) {
    if (strcmp(command, "PUT") == 0)
        return count == 3;

    if (strcmp(command, "GET") == 0 ||
        strcmp(command, "DEL") == 0)
        return count == 2;

    if (strcmp(command, "SHOW") == 0 ||
        strcmp(command, "UNDO") == 0 ||
        strcmp(command, "EXIT") == 0)
        return count == 1;

    return 0;
}

int hasExtraTokens(char *token) {
    return token != NULL;
}
