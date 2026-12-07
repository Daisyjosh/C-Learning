#include <stdio.h>
#include <stdlib.h>

int main(void){
    
    int rows=4;
    int columns=3;

    int (*arr)[columns] = malloc(rows*sizeof(*arr));

    if(arr==NULL){
        printf("Memory Allocation failed.\n");
        return 1;
    }
    free(arr);
    arr = NULL;

    int **arrr = malloc(rows*sizeof(arrr));

    if(arrr == NULL){
        printf("Memory allocation failed.\n");
        return 1;
    }
    int rowSizes[] = {2, 4, 3};
    for (int i = 0; i < rows; i++) {
        arrr[i] = malloc(rowSizes[i] * sizeof(*arrr[i]));

        if (arrr[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(arrr[j]);
            }

            free(arrr);
            return 1;
        }
    }
    free(arrr);
    arrr = NULL;

    int *array = malloc(rows*columns*sizeof(*arr));
    if(array == NULL){
        printf("Memory allocation failed.\n");
        return 1;
    }

    int value = 1;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            array[i * columns + j] = value++;
        }
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            printf("%d ", array[i * columns + j]);
        }

        printf("\n");
    }

    free(array);
    array = NULL;
    return 0;
}