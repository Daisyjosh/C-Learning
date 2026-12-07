#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
    struct Node *prev;
}Node;

int length(Node **head){
    if(*head == NULL){
        return 0;
    }
    int count = 0;
    Node *temp = *head;

    do{
        count++;
        temp = temp->next;
    }
    while(temp != *head);

    return count;
}
void insert_at_end(Node **head,int data){
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;
    if(*head == NULL){
        newNode->next = newNode;
        newNode->prev = newNode;
        *head = newNode;
        return;
    }
    Node *last = (*head)->prev;

    newNode->next = *head;
    newNode->prev = last;

    last->next = newNode;
    (*head)->prev = newNode;
}

void insert_at_beginning(Node **head,int data){
    Node *newNode = malloc(sizeof(Node));
    if(newNode==NULL){
        printf("Memory allocation failed.\n");
        return;
    }
    newNode->data = data;
    if(*head == NULL){
        newNode->next = newNode;
        newNode->prev = newNode;
        return;
    }
    Node *temp = *head;
    Node *last = (*head)->prev;
    newNode->prev = last;
    last->next = newNode;
    newNode->next = temp;
    *head = newNode;
}

void insert_at_position(Node **head, int data, int position){
    int n = length(head);

    if(position < 0 || position > n){
        printf("Invalid position.\n");
        return;
    }

    if(position == 0){
        insert_at_beginning(head,data);
        return;
    }
    
    if(position == n){
        insert_at_end(head,data);
        return;
    }

    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->data = data;

    Node *temp = *head;

    for(int i=0; i<position-1; i++){
        temp = temp->next;
    }

    newNode->next = temp->next;
    newNode->prev = temp;

    temp->next->prev = newNode;
    temp->next = newNode;

}

void traverse(Node *head){
    if(head == NULL){
        printf("List is empty.\n");
        return;
    }
    Node *temp = head;
    while(temp){
        printf("%d ",temp->data);
        temp = temp->next;
    }

}
int main(void){
    Node *head = NULL;
    insert_at_end(&head,1);
    insert_at_beginning(&head,0);
    printf("%d",length(&head));
    traverse(head);
    return 0;
}