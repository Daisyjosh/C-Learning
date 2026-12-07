#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
}Node;

int length(Node **head){
    if(*head == NULL){
        return 0;
    }
    Node *temp = *head;
    int count = 0;
    while(temp){
        count+=1;
        temp = temp->next;
    }
    return count;
}
void insert_at_beginning(Node **head, int data){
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
    newNode->next = *head;
    *head = newNode;

}

void insert_at_end(Node **head,int data){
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
    while(temp->next){
        temp = temp->next;
    }
    temp->next = newNode;
}

void insert_at_position(Node **head, int data, int position){
    int len = length(head);
    if(position == 0){
        insert_at_beginning(head,data);
    }
    else if(position == len){
        insert_at_end(head,data);
    }
    else if(position > len){
        printf("Index out of bound.\n");
    }
    else{
        Node *newNode = malloc(sizeof(Node));
        newNode->data = data;
        if(newNode == NULL){
            printf("Memory allocation failed.\n");
            return;
        }
        Node *temp = *head;
        for(int i=0; i<position-1 && temp != NULL; i++){
            temp = temp->next;
        }
        if(temp == NULL){
            printf("Invalid position.\n");
            free(newNode);
            return;
        }
        
        newNode->next = temp->next;
        temp->next = newNode;
    }
}

void traverse(Node **head){
    if(*head == NULL){
        printf("Linked List is Empty.\n");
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
    
    insert_at_end(&head,10);
    insert_at_end(&head,15);
    insert_at_end(&head,20);
    insert_at_end(&head,25);
    insert_at_end(&head,30);

    insert_at_beginning(&head,5);
    insert_at_beginning(&head,0);

    insert_at_position(&head,100,2);

    traverse(&head);

}