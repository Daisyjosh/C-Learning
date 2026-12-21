#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;

} Node;

typedef struct Queue{
    Node *front;
    Node *rear;
} Queue;

void enqueue(Queue *q, int value){
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL){
        printf("Memory allocation failed./n");
        return;
    }
    newNode->data = value;
    newNode->next = NULL;

    if(q->rear = NULL){
        q->front = q->rear = newNode;
        return;
    }

    q->rear->next = newNode;
    q->rear = newNode;

}

int dequeue(Queue *q){
    if(q->front == NULL){
        return -1;
    }

    Node *temp = q->front;
    int value = temp->data;

    q->front = q->front->next;

    if(q->front == NULL){
        q->rear == NULL;
    }

    free(temp);
    return value;
}

void push(Queue *q1, Queue *q2, int value){
    while(q1->front != NULL){
        enqueue(q2,dequeue(q1));
    }

    enqueue(q1,value);

    while(q2->front != NULL){
        enqueue(q1,dequeue(q2));
    }
}

void pop(Queue *q1){
    return dequeue(q1);
}

int main(){
    Queue q1 = {NULL, NULL};
    Queue q2 = {NULL, NULL};

    push(&q1,&q2,10);
    push(&q1,&q2,10);
    push(&q1,&q2,10);

    printf("%d\n", pop(&q1));
    printf("%d\n", pop(&q1));
    printf("%d\n", pop(&q1));   
    
    return 0;
    
}