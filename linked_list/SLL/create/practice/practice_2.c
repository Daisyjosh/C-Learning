#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;

void insert_node(Node **head, int data){
    Node *newNode = malloc(sizeof(Node));

    if(newNode == NULL){
        return ;
    }

    newNode->data = data;
    newNode->next = NULL;

    if(*head == NULL){
        *head = newNode;
        return;
    }
    Node *temp = *head;

    while(temp->next != NULL){
        temp = temp->next;
    }

    temp->next = newNode;
}

void traverse(Node *head){
    Node *temp = head;

    while(temp){
        printf("%d ",temp->data);
        temp = temp->next;
    }   
    printf("\n");

}
int main(void){
    Node *head1 = NULL;
    Node *head2 = NULL;

    insert_node(&head1,10);
    insert_node(&head1,20);

    insert_node(&head2,100);
    insert_node(&head2,200);

    traverse(head1);
    traverse(head2);
    return 0;
}