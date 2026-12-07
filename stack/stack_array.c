#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

int top = -1;
int stack[SIZE];

void push(int data){
    if(top == SIZE - 1){
        printf("Stack Overflow.\n");
        return;
    }
    stack[++top] = data;
}

void pop(){
    if(top == -1){
        printf("Stack Underflow.\n");
        return;   
    }

    printf("POPPED: %d\n",stack[top--]);

}

void peek(){
    if(top == -1){
        printf("Stack Underflow.\n");
        return;   
    }    
    printf("PEEK: %d\n",stack[top]);
}

void isEmpty(){
    if(top == -1){
        printf("Stack is empty");
    }
    else{
        printf("Stack is not empty");
    }
}

void display(){
    for(int i=top; i>=0; i--){
        printf("%d -> ",stack[i]);
    }
    printf("NULL\n");
}


int main(){
    push(10);
    push(20);

    push(30);

    display();

    peek();

    pop();
    pop();

}