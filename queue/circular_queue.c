#include <stdio.h>

#define SIZE 5

int queue[SIZE];
int front = -1;
int rear = -1;

void enqueue(int data){
    if((rear+1) % SIZE == front){
        printf("Queue overflow.\n");
        return;
    }

    if(front == -1){
        front = 0;
    }
    rear = (rear+1)%SIZE;
    queue[rear] = data;
}

void dequeue(){
    if(front == -1){
        printf("Queue underflow.\n");
        return;
    }
    
    printf("Dequeued: %d\n",queue[front]);

    if(front == rear){
        front = -1;
        rear = -1;
        return;
    }

    front = (front+1)%SIZE;

}

void peek(){
    if(front == -1){
        printf("Queue is empty.\n");
        return;
    }

    printf("Front: %d\n",queue[front]);
}

void display(){
    if(front == -1){
        printf("Queue is empty.\n");
        return;
    }

    int i = front;
    while(1){
        printf("%d -> ",queue[i]);
        if(i == rear){
            break;
        }
        i = (i+1)%SIZE;
    }
    printf("NULL\n");
}

int main(){
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);

    display();

    dequeue();
    dequeue();

    enqueue(50);
    enqueue(60);

    display();

    return 0;
}