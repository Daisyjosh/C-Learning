#include <stdio.h>
#include <stdlib.h>

int main(void){
    int rows = 3, cols=3;
    int *arr = malloc(rows*cols*sizeof(int));
    if(arr == NULL){
        printf("Memory Allocationfailed.");
        return 1;
    }
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            scanf("%d",&arr[i*cols+j]);
        }
    }
    
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            printf("%d ",arr[i*cols+j]);
        }
        printf("\n");
    }
    int new_rows = 5;
    int *temp = realloc(arr,new_rows*cols*sizeof(int));
    if(temp == NULL){
        printf("Reallocation failed");
        free(arr);
        return 1;
    }
    arr = temp;
    for(int i=rows; i<new_rows; i++){
        for(int j=0; j<cols; j++){
            scanf("%d",&arr[i*cols+j]);
        }
    }
    rows = new_rows;
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            printf("%d ",arr[i*cols+j]);
        }
        printf("\n");
    }
    free(arr);
    arr = NULL;
    return 0;
}