#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student{
    int roll;
    char name[50];
    float mark;
};

int main(){
    struct Student s1;

    s1.roll = 101;
    strcpy(s1.name,"Daisy");
    s1.mark = 90;

    printf("Roll Number: %d\n", s1.roll);
    printf("Name: %s\n", s1.name);
    printf("Mark: %.2f\n", s1.mark);

    struct Student s2 = {101,"Joshua",100};

    return 0;

}