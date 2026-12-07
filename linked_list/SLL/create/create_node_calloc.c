#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;


int main(){
    Node *node1 = calloc(1,sizeof(Node));
    Node *node2 = calloc(1,sizeof(Node));
    if(node1 == NULL || node2 == NULL){
        printf("Memory allocation failed.\n");
        return 1;
    }

    *node1 = (Node){10,node2};
    *node2 = (Node){20,NULL};

    Node *head = node1;
    Node *temp = head;

    while(temp!=NULL){
        printf("%d ",temp->data);
        temp =  temp->next;
    }

    free(node1);
    free(node2);

    node1 = node2 = NULL;
    return 0;
}