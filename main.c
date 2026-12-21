#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int ID;
    char name[40];
    int mark;
    struct Node *next;
} Node;

