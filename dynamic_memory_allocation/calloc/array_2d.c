#include <stdio.h>
#include <stdlib.h>

int main() {
    int rows = 3;
    int columns = 4;

    int (*arr)[columns] = calloc(rows, sizeof(*arr));

    if (arr == NULL) {
        return 1;
    }

    printf("Initial matrix:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            printf("%d ", arr[i][j]);
        }

        printf("\n");
    }

    arr[1][2] = 50;

    printf("\nModified matrix:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            printf("%d ", arr[i][j]);
        }

        printf("\n");
    }

    free(arr);

    return 0;
}