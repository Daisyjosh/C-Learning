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
    Node *temp = *head;
    int count=0;
    while(temp){
        count+=1;
        temp = temp->next;
    }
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
        *head = newNode;
        return;
    }
    Node *temp = *head;
    while(temp->next){
        temp = temp->next;
    }
    temp->next = newNode;
    temp->prev = temp;
}

void insert_at_beginning(Node **head,int data){
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL){
        printf("Memory Allocation failed.\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    newNode->prev = NULL;

    if(*head == NULL){
        *head = newNode;
        return;
    }
    Node *temp = *head;
    temp->prev = newNode;
    newNode->next = temp;
    *head = newNode;
    newNode->prev = NULL;
    
}

void insert_at_position(Node **head,int data,int position){
    int len = length(head);
    if(position == 0){
        insert_at_beginning(head,data);
    }
    else if(position == len){
        insert_at_end(head,data);
    }
    else if(position < 0 || position > len){
        printf("Invalid Index.\n");
        return;
    }
    else{
        Node *newNode = malloc(sizeof(Node));
        if(newNode == NULL){
            printf("Memory allocation failed.\n");
            return;
        }
        newNode->data = data;
        newNode->next = NULL;
        newNode->prev = NULL;
        Node *temp = *head;
        for(int i=0; i < position - 1 && temp != NULL; i++){
            temp = temp->next;
        }
        if(temp == NULL){
            printf("Invalid Index.\n");
            return;
        }
        
        newNode->next = temp->next;
        temp->next = newNode;
        newNode->prev = temp;
    }

}
void traverse(Node **head){
    if(*head == NULL){
        printf("Linked List is empty.\n");
        return;
    }
    Node *temp = *head;
    while(temp){
        printf("%d ",temp->data);
        temp = temp->next;
    }
}
int main(void){
    Node *head = NULL;

    insert_at_end(&head,1);
    insert_at_beginning(&head,0);
    insert_at_end(&head,2);
    insert_at_position(&head,5,2);
    traverse(&head);

    return 0;
}