#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 1009

typedef struct Node{
    int key;
    int frequency;
    struct Node *next;
}Node;

Node *table[TABLE_SIZE] = {NULL};

int hashFunction(int key){
    unsigned int value = (unsigned int)key;
    return value % TABLE_SIZE;
}

void insertOrUpdate(int key){
    int index = hashFunction(key);
    Node *current = table[index];

    while(current != NULL){
        if(current->key == key){
            current->frequency++;
            return;
        }
        current = current->next;
    }

    Node *newNode = malloc(sizeof(Node));

    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    newNode->key = key;
    newNode->frequency = 1;
    newNode->next = table[index];
    table[index] = newNode;
}

void display(void){
    for(int i = 0; i < TABLE_SIZE; i++){
        Node *current = table[i];

        while(current != NULL){
            printf("%d -> %d\n",current->key,current->frequency);
            current = current->next;
        }
    }
}

void freeTable(void){
    for(int i = 0; i < TABLE_SIZE; i++){
        Node *current = table[i];

        while(current != NULL){
            Node *temp = current;
            current = current->next;
            free(temp);
        }
    }
}

int main(void){
    int n;

    if(scanf("%d",&n)!=1 || n<=0){
        printf("Invalid array size.\n");
        return 1;
    }

    int *arr = malloc((size_t)n * sizeof(int));

    if(arr == NULL){
        printf("Memory allocation failed.\n");
        return 1;
    }

    for(int i = 0; i < n; i++){
        if(scanf("%d",&arr[i])!=1){
            printf("Invalid input.\n");
            free(arr);
            return 1;
        }
    }

    for(int i = 0; i < n; i++){
        insertOrUpdate(arr[i]);
    }

    display();

    free(arr);
    freeTable();

    return 0;
}