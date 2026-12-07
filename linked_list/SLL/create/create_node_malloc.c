#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;

int main(){
    Node *node1 = malloc(sizeof(Node));
    Node *node2 = malloc(sizeof(Node));

    if(node1 == NULL || node2 == NULL){
        return 1;
    }

    node1->data = 10;
    node2->data = 20;

    node1->next = node2;
    node2->next = NULL;

    Node *head = node1;
    Node *temp = head;

    while(temp != NULL){
        printf("%d ",temp->data);
        temp = temp->next;
    }

    free(node1);
    free(node2);

    node1 = NULL;
    node2 = NULL;

    return 0;
}