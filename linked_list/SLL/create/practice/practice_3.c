#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
}Node;

typedef struct LinkedList{
    Node *head;
} LinkedList;

void insert_node(LinkedList *LL,int data){
    Node *newNode = malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if(LL->head == NULL){
        LL->head = newNode;
        return;
    }
    Node *temp = LL->head;
    while(temp->next){
        temp = temp->next;
    }
    temp->next = newNode;
}

void traverse(LinkedList *LL){
    Node *temp = LL->head;
    while(temp){
        printf("%d ",temp->data);
        temp = temp->next;
    }
}
int main(void){
    LinkedList list1 = {NULL};
    insert_node(&list1,1);
    insert_node(&list1,2);
    insert_node(&list1,3);
    insert_node(&list1,4);
    insert_node(&list1,5);

    traverse(&list1);

    return 0;

}