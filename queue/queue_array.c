#include <stdio.h>

#define SIZE 10

int queue[SIZE];
int front = -1;
int rear = -1;

void enqueue(int data){
    if(rear == SIZE - 1){
        printf("Queue Overflow.\n");
        return;
    }

    if(front == -1){
        front = 0;
    }

    queue[++rear] = data;
}

void dequeue(){
    if(front == -1 || front > rear){
        printf("Queue is Empty.\n");
        return;
    }
    front++;
    if(front >rear){
        front  = -1;
        rear = -1;
    }
}

void peek(){
    if(front == -1){
        printf("Queue is Empty.\n");
        return;
    }

    printf("FRONT: %d\n",queue[front]);
}
void display(){
    if(front == -1){
        printf("Queue is Empty.\n");
        return;
    }
    for(int i=front; i<=rear; i++){
        printf("%d -> ",queue[i]);
    }
    printf("NULL\n");
}
int main(){
    enqueue(10);
    enqueue(20);
    enqueue(30);

    display();

    dequeue();

    display();
}