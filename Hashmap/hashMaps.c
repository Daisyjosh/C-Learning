#include <stdio.h>
#include <stdlib.h>
#define SIZE 100

typedef struct Node{
    int key;
    int value;
    struct Node *next;
} Node;

typedef struct HashMap{
    Node *bucket[SIZE];
    int size;
} HashMap;

int hashFunction(int key){
    return key % SIZE;
}

void init(HashMap *map){
    for(int i=0; i<SIZE; i++){
        map->bucket[i] = NULL;
    }
    map->size = 0;
}

void put(HashMap *map, int key, int value){
    int index = hashFunction(key);
    
    Node *temp = map->bucket[index];
    
    while(temp!=NULL){
        if(temp->key == key){
            temp->value = value;
            return;
        }
        temp = temp->next;
    }
    
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL){
        printf("Memory allocation failed.\n");
        return;
    }
    newNode->key = key;
    newNode->value = value;
    newNode->next = map->bucket[index];
    
    map->bucket[index] = newNode;
    map->size++;
}

int get(HashMap *map, int key, int *result){
    int index = hashFunction(key);
    
    Node *temp = map->bucket[index];
    
    while(temp != NULL){
        if(temp->key == key){
            *result = temp->value;
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}


int contains(HashMap *map, int key){
    int index = hashFunction(key);
    
    Node *temp = map->bucket[index];
    
    while(temp != NULL){
        if(temp->key == key){
            return 1;
        }
        
        temp = temp->next;
    }
    
    return 0;
}

int Remove(HashMap *map, int key){
    int index = hashFunction(key);
    
    Node *temp = map->bucket[index];
    Node *prev = NULL;
    while(temp!=NULL){
        if(temp->key == key){
            if(prev == NULL){
                map->bucket[index] = temp->next;
            }
            else{
                prev->next = temp->next;
            }
            free(temp);
            return 1;
        }
        prev = temp;
        temp = temp->next;
    }
    
    return  0;
}

void freeMap(HashMap *map){
    for(int i=0; i<SIZE; i++){
        Node *temp = map->bucket[i];
        while(temp!=NULL){
            Node *next = temp->next;
            free(temp);
            temp = next;
        }
        
        map->bucket[i] = NULL;
    }
}

void display(HashMap *map){
    for(int i=0; i<SIZE; i++){
        Node *temp = map->bucket[i];
        printf("%d: ", i);
        while(temp!=NULL){
            printf("(%d, %d) -> ",temp->key,temp->value);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

int main(){
    HashMap map;
    int value;

    init(&map);

    printf("Inserting elements:\n");
    put(&map,10,100);
    put(&map,20,200);
    put(&map,30,300);
    put(&map,110,400);
    put(&map,-5,500);

    display(&map);
    printf("\nSize: %d\n",map.size);

    printf("\nUpdating existing key:\n");
    put(&map,10,999);
    display(&map);

    printf("\nSearching for key 20:\n");
    if(get(&map,20,&value)){
        printf("Key: 20, Value: %d\n",value);
    }
    else{
        printf("Key not found.\n");
    }

    printf("\nChecking key existence:\n");
    printf("Key 30: %s\n",contains(&map,30)?"Found":"Not found");
    printf("Key 50: %s\n",contains(&map,50)?"Found":"Not found");

    printf("\nDeleting key 20:\n");
    if(Remove(&map,20)){
        printf("Key deleted successfully.\n");
    }
    else{
        printf("Key not found.\n");
    }

    printf("\nHashMap after deletion:\n");
    display(&map);
    printf("\nSize: %d\n",map.size);

    printf("\nDeleting a non-existing key:\n");
    if(Remove(&map,50)){
        printf("Key deleted successfully.\n");
    }
    else{
        printf("Key not found.\n");
    }

    freeMap(&map);

    printf("\nAfter freeing HashMap:\n");
    printf("Size: %d\n",map.size);

    return 0;
}