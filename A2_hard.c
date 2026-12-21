#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 7
typedef struct Node{
    int key;
    int value;
    struct Node *next;
} Node;

typedef struct StackNode{
    int key;
    int value;
    const char *command;
} StackNode;


StackNode *stack[10000];
Node *buckets[SIZE];
int stack_size = 0;
int hashfunction(int key){
    return key%SIZE;
}

void put(int key,int value, int flag){
    int index = hashfunction(key);
    
    Node *temp = buckets[index];
    
    while(temp!=NULL){
        if(temp->key == key){
            if(flag){
                StackNode *node = malloc(sizeof(StackNode));
                if(node == NULL){
                    printf("Memory allocation failed.\n");
                    return;
                }
                node->key = key;
                node->value = temp->value;
                node->command="UPDATE";
                stack[stack_size++] = node;
                temp->value = value;
            
                printf("Updated key %d\n",key);
                return;
            }
            
            temp->value = value;
            
            printf("Undo successful\n");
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
    newNode->next = buckets[index];
    buckets[index] = newNode;

    if(flag){
        StackNode *node = malloc(sizeof(StackNode));
        if(node == NULL){
            printf("Memory allocation failed.\n");
            return;
        }    
        node->key = key;
        node->value = value;
        node->command="INSERT";
        stack[stack_size++] = node; 
        printf("Inserted key %d\n",key);   
        return;
    }

    
    printf("Undo successful\n");
    return;
    
}

void get(int key){
    int index = hashfunction(key);
    
    Node *temp = buckets[index];
    
    while(temp != NULL){
        if(temp->key == key){
            printf("Value of key %d: %d\n",temp->key, temp->value);
            return;
        }
        temp = temp->next;
    }
    
    printf("Key not found.\n");
    return;
}

void delete(int key, int flag){
    int index = hashfunction(key);
    
    Node *temp = buckets[index];
    Node *prev = NULL;
    
    while(temp != NULL){
        if(temp->key == key){
            if(prev == NULL){
                buckets[index] = temp->next;
            }
            else{
                prev->next = temp->next;
            }
            if(flag){
                StackNode *node = malloc(sizeof(StackNode));
                if(node == NULL){
                    printf("Memory allocation failed.\n");
                    return;
                }
                node->key = key;
                node->value = temp->value;
                node->command= "DELETE";
                stack[stack_size++] = node;
                printf("Deleted key %d\n",temp->key);
                free(temp);
                return;
                
            }
            printf("Undo successful\n");
            free(temp);
            return;
            
        }
        prev = temp;
        temp = temp->next;
    }
    
    printf("Key not found.\n");
    return;
}

void show(){
    for(int i=0; i<SIZE; i++){
        Node *temp = buckets[i];
        printf("Bucket %d: ",i);
        while(temp!=NULL){
            printf("[%d:%d] -> ",temp->key,temp->value);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}


int main(){
    char input[100];
    char command[50];
    int key = 0;
    int value = 0;
    while(fgets(input,sizeof(input),stdin)){
        int count = sscanf(input,"%49s %d %d",command,&key,&value);
        
        if (strcmp(command, "PUT") == 0 && count == 3){
            put(key, value,1);
        }
        else if (strcmp(command, "GET") == 0 && count == 2){
            get(key);
        }
        else if (strcmp(command, "DEL") == 0 && count == 2){
            delete(key,1);
        }
        else if (strcmp(command, "SHOW") == 0 && count == 1){
            show();
        }
        else if(strcmp(command,"UNDO") == 0 && count == 1){
            int top_index = stack_size - 1;
            StackNode *temp = stack[top_index];
            const char *undo_command = temp->command;
            if(strcmp(undo_command,"INSERT") == 0){
                delete(temp->key,0);
            }
            else if(strcmp(undo_command,"DELETE") == 0){
                put(temp->key,temp->value,0);
            }
            else if(strcmp(undo_command,"UPDATE") == 0){
                put(temp->key,temp->value,0);
            }
            free(temp);
            stack_size--;

        }
        else if (strcmp(command, "EXIT") == 0 && count == 1){
            break;
        }
        else{
            printf("Invalid command.\n");
        }
        
    }
    
    return 0;
}