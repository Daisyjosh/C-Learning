
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

typedef struct Node {
    int key;
    int value;
    struct Node *next;
} Node;

Node *table[SIZE] = {NULL};

int hashfunction(int key) {
    int index = key % SIZE;
    if(index < 0) {
        index += SIZE;
    }
    return index;
}

void insert(int key, int value) {
    int index = hashfunction(key);
    Node *temp = table[index];

    while(temp != NULL) {
        if(temp->key == key) {
            temp->value = value;
            printf("Key updated successfully.\n");
            return;
        }
        temp = temp->next;
    }

    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newNode->key = key;
    newNode->value = value;
    newNode->next = table[index];
    table[index] = newNode;

    printf("Key inserted successfully.\n");
}

void search(int key) {
    int index = hashfunction(key);
    Node *temp = table[index];

    while(temp != NULL) {
        if(temp->key == key) {
            printf("Key: %d, Value: %d\n", key, temp->value);
            return;
        }
        temp = temp->next;
    }

    printf("Key not found.\n");
}

void delete(int key) {
    int index = hashfunction(key);
    Node *temp = table[index];
    Node *prev = NULL;

    while(temp != NULL) {
        if(temp->key == key) {
            if(prev == NULL) {
                table[index] = temp->next;
            } else {
                prev->next = temp->next;
            }

            free(temp);
            printf("Key deleted successfully.\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("Key not found.\n");
}

void display() {
    for(int i = 0; i < SIZE; i++) {
        printf("[%d]: ", i);

        Node *temp = table[i];

        while(temp != NULL) {
            printf("(%d, %d) -> ", temp->key, temp->value);
            temp = temp->next;
        }

        printf("NULL\n");
    }
}

void freeHashMap() {
    for(int i = 0; i < SIZE; i++) {
        Node *temp = table[i];

        while(temp != NULL) {
            Node *nextNode = temp->next;
            free(temp);
            temp = nextNode;
        }

        table[i] = NULL;
    }
}

int main() {
    int choice, key, value;

    while(1) {
        printf("\n--- HASH MAP ---\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Update\n");
        printf("4. Delete\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        if(scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        switch(choice) {
            case 1:
                printf("Enter key and value: ");
                if(scanf("%d %d", &key, &value) != 2) {
                    printf("Invalid input.\n");
                    freeHashMap();
                    return 1;
                }
                insert(key, value);
                break;

            case 2:
                printf("Enter key to search: ");
                if(scanf("%d", &key) != 1) {
                    printf("Invalid input.\n");
                    freeHashMap();
                    return 1;
                }
                search(key);
                break;

            case 3:
                printf("Enter key and new value: ");
                if(scanf("%d %d", &key, &value) != 2) {
                    printf("Invalid input.\n");
                    freeHashMap();
                    return 1;
                }
                insert(key, value);
                break;

            case 4:
                printf("Enter key to delete: ");
                if(scanf("%d", &key) != 1) {
                    printf("Invalid input.\n");
                    freeHashMap();
                    return 1;
                }
                delete(key);
                break;

            case 5:
                display();
                break;

            case 6:
                freeHashMap();
                printf("HashMap memory released. Exiting.\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    freeHashMap();
    return 0;
}
