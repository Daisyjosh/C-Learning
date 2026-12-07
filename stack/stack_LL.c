#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
}Node;


void push(Node **head, int data){
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    if(*head == NULL){
        *head = newNode;
        return;
    }
    Node *temp = *head;
    newNode->next = temp;
    *head = newNode;
}

void pop(Node **head){
    if(*head == NULL){
        printf("Stack Underflow.\n");
        return;
    }

    Node *temp = *head;

    printf("POPPED: %d\n",temp->data);

    *head = temp->next;

    free(temp);
}

void peek(Node *head){
    if(head == NULL){
        printf("Stack Underflow.\n");
        return;
    }

    Node *temp = head;
    printf("Peek Value: %d\n",temp->data);
}

void isEmpty(Node **head){
    if(*head == NULL){
        printf("Stack is Empty.\n");
        
    }    
    else{
        printf("Stack is not Empty.\n");
        
    }
}

void display(Node *head){
    if(head == NULL){
        printf("Stack Underflow.\n");
        return;
    }
    Node *temp = head;
    while(temp){
        printf("%d -> ",temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
    
}
int main(){
    Node *head = NULL;
    push(&head,1);
    push(&head,2);
    display(head);
    peek(head);
    pop(&head);
    pop(&head);
    pop(&head);
}