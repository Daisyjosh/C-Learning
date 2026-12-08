#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;

Node createNode(int data){
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        return EXIT_FAILURE;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

int lengthofLL(Node *head){
    if(head == NULL){
        printf("Linked List is Empty.\n");
        return -1;
    }
    
    Node *temp = head;
    int count = 0;
    while(temp){
        count++;
        temp = temp->next;
    }
    return count;
}


void insertAtEnd(Node **head, int data){
    Node *newNode = createNode(data);
    if(*head == NULL){
        head = newNode;
        return;
    }
    
    Node *temp = *head;
    while(temp->next){
        temp=temp->next;
    }
    temp->next = newNode;
}

void insertAtBeginning(Node **head, int data){
    Node *newNode = createNode(data);
    if(*head == NULL){
        head = newNode;
        return;
    }
    
    Node *temp = *head;
    newNode->next = temp;
    *head = newNode;
}

void insertAtPos(Node **head, int data, int position){
    int len = lengthofLL(head);
    
    if(len == 0){
        insertAtBeginning(head,data);
    }
    else if(len == pos){
        insertAtEnd(head,data);
    }
    else if(len < pos){
        printf("Index out of bound.\n");
    }
    else{
        Node *newNode = createNode(data);
        
        Node *temp = *head;
        for(int i=0; i<position-1 && temp != NULL; i++){
            temp = temp->next;
        }
        if(temp == NULL){
            printf("Invalid Input.\n");
            free(newNode);
            return;
        }
        
        newNode->next = temp->next;
        temp->next = newNode;
    }   
    
}


void deleteAtBeg(Node **head){
    if(*head == NULL){
        printf("LL is empty.\n");
        return;
    }
    
    Node *temp = *head
    
    *head = temp->next;
    free(temp);
    
}


void deleteAtEnd(Node **head){
    if(*head == NULL){
        printf("LL is emtpy.\n");
        return;
    }
    Node *temp = *head;
    if(temp->next == NULL){
        free(temp);
        *head = NULL;
        return;
    }
    
    while(temp->next->next){
        temp = temp->next;
    }
    Node *delNode = temp->next;
    temp->next = NULL;
    free(delNode);
}

void deleteAtPos(Node **head, int pos){
    int len = lengthofLL(head);
    if(*head == NULL){
        printf("LL is empty.\n");
        return;
    }
    if(pos == 0){
        deleteAtBeg(head);
    }
    else if(pos == len-1){
        deleteAtEnd(head);
    }
    else if(pos > len || pos == len || pos < 0){
        printf("Invalid position.\n");
    }
    else{
        Node *temp = *head;
        
        for(int i=0; i < pos-1 && temp!=NULL; i++){
            temp = temp->next;
        }
        
        if(temp == NULL){
            printf("invalid position.\n");
            return;
        }
        
        Node *next = temp->next->next;
        Node *delNode = temp->next;
        temp->next = next;
        free(delNode);
    }
}