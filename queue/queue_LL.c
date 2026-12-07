#include <stdlib.h>
#include <stdio.h>


typedef struct Node{
    int data;
    struct Node *next;
} Node;

Node *front = NULL;
Node *rear = NULL;

void enqueue(int data){
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        return;
    }
    newNode->data = data;
    newNode->next = NULL;
    if(front == NULL){
        front = newNode;
        rear = newNode;
        return;
    }
    
    rear->next = newNode;
    rear = newNode;
}

void dequeue(){
    if(front == NULL){
        printf("Queue is Empty.\n");
        return;
    }
    Node *temp = front;
    front = front->next;
    if(front == NULL){
        rear = NULL;
    }
    free(temp);
}

void display(){
    if(front == NULL){
        printf("Queue is Empty.\n");
        return;
    }
    Node *temp = front;
    while(temp){
        printf("%d -> ",temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}
int main(){
    enqueue(10);
    enqueue(20);
    enqueue(30);

    display();

    dequeue();
    dequeue();
    
    display();
}