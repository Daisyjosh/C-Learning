#include <stdio.h>
#include <stdlib.h>

int main(void){
    int rows=3,cols=3;
    int (*arr)[cols] = malloc(rows*sizeof(*arr));
    if(arr == NULL){
        printf("Memory allocation failed.\n");
        return 1;
    }
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            scanf("%d",&arr[i][j]);
        }
    }
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            printf("%d ",arr[i][j]);
        }
        printf("\n");
    }

    int (*temp)[cols] = realloc(arr,5*sizeof(*temp));
    if(temp == NULL){
        printf("Memory allocation failed.\n");
        free(arr);
        return 1;
    }

    arr = temp;
    for(int i=rows; i<5; i++){
        for(int j=0; j<cols; j++){
            scanf("%d",&arr[i][j]);
        }
    }
    rows = 5;
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            printf("%d ",arr[i][j]);
        }
        printf("\n");
    }
    free(arr);
    arr=NULL;
    return 0;
}