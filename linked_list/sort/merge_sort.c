#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
}Node;

Node *createNode(int data){
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

Node *insertEnd(Node *head,int data){
    Node *newNode = createNode(data);

    if(head == NULL){
        return newNode;
    }

    Node *temp = head;
    while(temp->next != NULL){
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

Node *merge(Node *left, Node *right){
    Node dummy;
    Node *tail = &dummy;

    dummy.next = NULL;

    while(left != NULL && right != NULL){
        if(left->data <= right->data){
            tail->next = left;
            left = left->next;
        }
        else{
            tail->next = right;
            right = right->next;

        }
        tail = tail->next;
    }

    if(left != NULL){
        tail->next = left;
    }
    else{
        tail->next = right;
    }


    return dummy.next;
}


Node *mergeSort(Node *head){
    if(head == NULL || head->next == NULL){
        return head;
    }

    Node *slow = head;
    Node *fast = head->next;

    while(fast != NULL && fast->next == NULL){
        slow = slow->next;
        fast = fast->next->next;
    }

    Node *right = slow->next;
    slow->next = NULL;

    Node *left = mergeSort(head);
    right = mergeSort(right);

    return merge(left,right);
}

void display(Node *head){
    while(head != NULL){
        printf("%d ",head->data);
        head = head->next;
    }
    printf("\n");
}


void freeList(Node *head){
    while(head != NULL){
        Node *temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    Node *head = NULL;
    int n, data;

    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%d", &data);
        head = insertEnd(head, data);
    }

    head = mergeSort(head);

    display(head);

    freeList(head);

    return 0;
}