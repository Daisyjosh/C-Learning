
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

typedef struct Node {
    int key;
    int value;
    struct Node *next;
} Node;

Node *table[SIZE];

int hash(int key) {
    return key % SIZE;
}

void insert(int key, int value) {
    int index = hash(key);

    Node *temp = table[index];

    while (temp != NULL) {
        if (temp->key == key) {
            temp->value = value;
            return;
        }
        temp = temp->next;
    }

    Node *newNode = malloc(sizeof(Node));

    if (newNode == NULL) {
        return;
    }

    newNode->key = key;
    newNode->value = value;
    newNode->next = table[index];

    table[index] = newNode;
}

int search(int key) {
    int index = hash(key);

    Node *temp = table[index];

    while (temp != NULL) {
        if (temp->key == key) {
            return temp->value;
        }
        temp = temp->next;
    }

    return -1;
}

void delete(int key) {
    int index = hash(key);

    Node *temp = table[index];
    Node *prev = NULL;

    while (temp != NULL) {
        if (temp->key == key) {
            if (prev == NULL) {
                table[index] = temp->next;
            } else {
                prev->next = temp->next;
            }

            free(temp);
            return;
        }

        prev = temp;
        temp = temp->next;
    }
}

void display() {
    for (int i = 0; i < SIZE; i++) {
        Node *temp = table[i];

        printf("%d: ", i);

        while (temp != NULL) {
            printf("(%d, %d) -> ", temp->key, temp->value);
            temp = temp->next;
        }

        printf("NULL\n");
    }
}

void freeTable() {
    for (int i = 0; i < SIZE; i++) {
        Node *temp = table[i];

        while (temp != NULL) {
            Node *next = temp->next;
            free(temp);
            temp = next;
        }

        table[i] = NULL;
    }
}

int main() {
    insert(101, 500);
    insert(102, 600);
    insert(111, 700);
    insert(103, 800);

    display();

    printf("\nSearch 111: %d\n", search(111));

    delete(111);

    printf("\nAfter deletion:\n");
    display();

    freeTable();

    return 0;
}
