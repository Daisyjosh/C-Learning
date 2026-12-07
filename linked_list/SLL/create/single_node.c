#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;

Node *head = NULL;

int main(){
    Node *newNode = malloc(sizeof(Node));
    Node *newNode2 = calloc(1,sizeof(Node));

    if(newNode == NULL || newNode2 == NULL){
        return 1;
    }
    
    *newNode = (Node){10,newNode2};
    *newNode2 = (Node){20,NULL};

    head = newNode;

    free(newNode);
    free(newNode2);

    newNode = NULL;
    newNode2 = NULL;

    return 0;

}