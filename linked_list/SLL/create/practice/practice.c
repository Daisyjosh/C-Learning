#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;

Node *head = NULL;
void insert_node(int data){
    Node *temp = head;
    Node *newNode = malloc(sizeof(Node));
    newNode->data = data;
    if(head == NULL){
        head = newNode;
        head->next = NULL;
        return;
    }
    while(temp->next != NULL){
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->next = NULL;

}

void traverse_list(){
    Node *temp = head;
    while(temp){
        printf("%d ",temp->data);
        temp = temp->next;
    }

}
int main(void){
    insert_node(5);
    insert_node(6);
    traverse_list();
}