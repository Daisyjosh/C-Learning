#include <stdio.h>
#include <string.h>

int main(){
    char line[100];
    if(fgets(line,100,stdin) ==  NULL){
        printf("Invalid input.\n");
        return 0;
    }
    line[strcspn(line,"\n")] = '\0';
    char command[20];
    int key;
    int value;
    sscanf(line,"%s %d %d",command,&key,&value);
    printf("%s %d %d",command,key,value);
    return 0;
}