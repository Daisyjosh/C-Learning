#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

int parseInt(char *str, int *result) {
    char *endptr;
    errno = 0;

    long num = strtol(str, &endptr, 10);

    if (str == endptr || *endptr != '\0' || errno == ERANGE)
        return 0;

    if (num < INT_MIN || num > INT_MAX)
        return 0;

    *result = (int)num;
    return 1;
}

int main(void) {
    char buffer[100];

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        printf("Input error\n");
        return 1;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    char *command = strtok(buffer, " \t");
    char *keyToken = strtok(NULL, " \t");
    char *valueToken = strtok(NULL, " \t");
    char *extraToken = strtok(NULL, " \t");

    if (command == NULL || keyToken == NULL || valueToken == NULL || extraToken != NULL) {
        printf("Invalid input\n");
        return 1;
    }

    if (strcmp(command, "PUT") != 0) {
        printf("Invalid command\n");
        return 1;
    }

    int key, value;

    if (!parseInt(keyToken, &key) || !parseInt(valueToken, &value)) {
        printf("Invalid integer\n");
        return 1;
    }

    printf("Command: %s\n", command);
    printf("Key: %d\n", key);
    printf("Value: %d\n", value);

    return 0;
}
