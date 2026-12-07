#include <stdio.h>
#include <stdlib.h>

int main(void){
    int rows, cols;
    scanf("%d %d", &rows, &cols);

    int **arr = malloc(rows * sizeof(*arr));

    if(arr == NULL){
        printf("Memory allocation failed.");
        return 1;
    }

    for(int i = 0; i < rows; i++){
        arr[i] = malloc(cols * sizeof(*arr[i]));

        if(arr[i] == NULL){
            for(int j = 0; j < i; j++){
                free(arr[j]);
            }
            free(arr);
            printf("Memory allocation failed.");
            return 1;
        }
    }

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            scanf("%d", &arr[i][j]); // pointer equivalent *(*(arr + i) + j)
        }
    }

    printf("Original array:\n");

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    int new_rows = 5;

    if(new_rows < rows){
        printf("New row count cannot be smaller than the current row count.\n");

        for(int i = 0; i < rows; i++){
            free(arr[i]);
        }
        free(arr);
        return 1;
    }

    int **temp = realloc(arr, new_rows * sizeof(*arr));

    if(temp == NULL){
        printf("Reallocation failed.\n");

        for(int i = 0; i < rows; i++){
            free(arr[i]);
        }
        free(arr);
        return 1;
    }

    arr = temp;

    for(int i = rows; i < new_rows; i++){
        arr[i] = malloc(cols * sizeof(*arr[i]));

        if(arr[i] == NULL){
            printf("Memory allocation failed.\n");

            for(int j = rows; j < i; j++){
                free(arr[j]);
            }

            for(int j = 0; j < rows; j++){
                free(arr[j]);
            }

            free(arr);
            return 1;
        }
    }

    printf("Enter elements for the newly added rows:\n");

    for(int i = rows; i < new_rows; i++){
        for(int j = 0; j < cols; j++){
            scanf("%d", &arr[i][j]);
        }
    }

    rows = new_rows;

    printf("Expanded array:\n");

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    for(int i = 0; i < rows; i++){
        free(arr[i]);
    }

    free(arr);
    arr = NULL;

    return 0;
}